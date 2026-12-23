#include "BanLists.h"
#include "Config.h"
#include "Json.h"
#include "Util.h"

// Exported limit table of the mod loader (GetCardLimits, indexed by card int ID)
#include "BanList.h"

#include <algorithm>
#include <atomic>
#include <cstdio>
#include <cstring>
#include <filesystem>
#include <map>
#include <mutex>
#include <unordered_map>

namespace Browser::BanLists
{
	namespace
	{
		const char* FilePath = ".\\mods\\banlists.json";
		const char* DefaultName = "Default";

		// Same values as Shared::Types::CardLimit
		enum : uint16_t { Forbidden = 0, Limited = 1, SemiLimited = 2, Unlimited = 3 };

		constexpr size_t LimitTableSize = 4096;
		constexpr uint32_t StockCardCount = 1115;

		struct List
		{
			std::string name;
			// The card names as written in the file
			std::vector<std::string> forbidden, limited, semiLimited;
			// Part of the lobby fingerprint
			std::string suffix;
		};
		struct Resolved
		{
			bool done = false;
			// int ID -> limit
			std::vector<std::pair<uint16_t, uint16_t>> limits;
			std::vector<std::string> missing;
		};

		// Filled by Load before any other thread uses them, read-only afterwards
		std::vector<List> gLists;

		std::atomic<int> gSelected = DefaultIndex;
		std::atomic<int> gApplied = DefaultIndex;

		// Everything below is guarded by gApplyMutex
		std::mutex gApplyMutex;
		std::vector<Resolved> gResolved;
		bool gHaveDefault = false;
		uint16_t gDefaultLimits[LimitTableSize] = {};
		bool gHaveNameIndex = false;
		std::unordered_map<std::string, std::vector<uint16_t>> gNameIndex;

		// Lower-case letters and digits only, so "Harpie's Feather Duster", "Harpies Feather Duster"
		// and "harpie’s feather duster" all match. Non-ASCII characters are dropped.
		std::string Normalize(const std::string& text)
		{
			std::string out;
			out.reserve(text.size());
			for (unsigned char c : text)
			{
				if (c >= 'A' && c <= 'Z') out.push_back((char)(c - 'A' + 'a'));
				else if ((c >= 'a' && c <= 'z') || (c >= '0' && c <= '9')) out.push_back((char)c);
			}
			return out;
		}

		std::string Trim(const std::string& text)
		{
			size_t first = text.find_first_not_of(" \t\r\n");
			if (first == std::string::npos) return {};
			size_t last = text.find_last_not_of(" \t\r\n");
			return text.substr(first, last - first + 1);
		}

		// Card names from an array, or from every array inside an object
		void ReadNames(const Json::Value& value, std::vector<std::string>& out)
		{
			if (value.IsArray())
			{
				for (const auto& item : value.Items())
				{
					std::string name = Trim(item.AsString());
					if (!name.empty()) out.push_back(name);
				}
			}
			else if (value.IsObject())
			{
				for (const auto& [key, member] : value.Members()) ReadNames(member, out);
			}
		}

		std::string ComputeSuffix(const List& list)
		{
			uint64_t hash = 14695981039346656037ull;
			auto mix = [&hash](const std::string& text)
				{
					for (unsigned char c : text) { hash ^= c; hash *= 1099511628211ull; }
					hash ^= 0xFF; hash *= 1099511628211ull;
				};
			auto mixCategory = [&](const char* tag, const std::vector<std::string>& names)
				{
					std::vector<std::string> normalized;
					for (const auto& name : names) normalized.push_back(Normalize(name));
					std::sort(normalized.begin(), normalized.end());
					normalized.erase(std::unique(normalized.begin(), normalized.end()), normalized.end());
					mix(tag);
					for (const auto& name : normalized) mix(name);
				};

			mix(Normalize(list.name));
			mixCategory("#forbidden", list.forbidden);
			mixCategory("#limited", list.limited);
			mixCategory("#semilimited", list.semiLimited);
			return std::format("-bl{:016x}", hash);
		}

		bool ReadFile(std::string& text)
		{
			FILE* file = nullptr;
			if (fopen_s(&file, FilePath, "rb") != 0 || !file) return false;
			char buffer[16 * 1024];
			size_t read;
			while ((read = fread(buffer, 1, sizeof(buffer), file)) > 0) text.append(buffer, read);
			fclose(file);
			// UTF-8 byte order mark
			if (text.size() >= 3 && (unsigned char)text[0] == 0xEF && (unsigned char)text[1] == 0xBB && (unsigned char)text[2] == 0xBF) text.erase(0, 3);
			return true;
		}

		bool NameTaken(const std::string& name)
		{
			if (Normalize(name) == Normalize(DefaultName)) return true;
			for (const auto& list : gLists)
			{
				if (Normalize(list.name) == Normalize(name)) return true;
			}
			return false;
		}

		void ReadList(const Json::Value& object, size_t position)
		{
			if (!object.IsObject())
			{
				Logf("Ban lists: entry {} is not an object, skipped", position + 1);
				return;
			}

			List list;
			for (const auto& [key, value] : object.Members())
			{
				std::string field = Normalize(key);
				if (field == "name") list.name = Trim(value.AsString());
				else if (field == "forbidden" || field == "banned") ReadNames(value, list.forbidden);
				else if (field == "limited") ReadNames(value, list.limited);
				else if (field == "semilimited") ReadNames(value, list.semiLimited);
			}

			if (list.name.empty())
			{
				Logf("Ban lists: entry {} has no Name, skipped", position + 1);
				return;
			}
			if (NameTaken(list.name))
			{
				std::string base = list.name;
				int number = 2;
				do list.name = std::format("{} ({})", base, number++); while (NameTaken(list.name));
				Logf("Ban lists: the name '{}' is used twice, the second one is called '{}'", base, list.name);
			}

			list.suffix = ComputeSuffix(list);
			Logf("Ban lists: '{}' ({} forbidden, {} limited, {} semi-limited)", list.name, list.forbidden.size(), list.limited.size(), list.semiLimited.size());
			gLists.push_back(std::move(list));
		}

		uint32_t CardCount()
		{
			std::error_code error;
			auto size = std::filesystem::file_size("data\\bin#\\CARD_ID.bin", error);
			if (error || size < 2) return StockCardCount;
			return (std::min)((uint32_t)(size / 2), (uint32_t)LimitTableSize);
		}

		// Card name (normalized) -> int IDs, from the game's own name table
		void BuildNameIndex()
		{
			if (gHaveNameIndex) return;

			// FUN at 0x402290: returns the 64-byte name entry of an int ID (loads the table on first use)
			auto getCardName = reinterpret_cast<char* (__cdecl*)(uint16_t)>(0x00402290);

			uint32_t count = CardCount();
			for (uint32_t intID = 1; intID < count; intID++)
			{
				const char* name = getCardName((uint16_t)intID);
				if (!name) continue;
				std::string key = Normalize(std::string(name, strnlen(name, 64)));
				if (!key.empty()) gNameIndex[key].push_back((uint16_t)intID);
			}
			gHaveNameIndex = true;
			Logf("Ban lists: {} card names indexed ({} int IDs)", gNameIndex.size(), count);
		}

		const Resolved& Resolve(int index)
		{
			Resolved& resolved = gResolved[index];
			if (resolved.done) return resolved;

			BuildNameIndex();
			const List& list = gLists[index - 1];

			// The strictest limit wins when a card is in more than one category
			std::map<uint16_t, uint16_t> limits;
			auto add = [&](const std::vector<std::string>& names, uint16_t limit)
				{
					for (const auto& name : names)
					{
						auto found = gNameIndex.find(Normalize(name));
						if (found == gNameIndex.end())
						{
							resolved.missing.push_back(name);
							continue;
						}
						for (uint16_t intID : found->second)
						{
							auto [it, inserted] = limits.emplace(intID, limit);
							if (!inserted) it->second = (std::min)(it->second, limit);
						}
					}
				};
			add(list.forbidden, Forbidden);
			add(list.limited, Limited);
			add(list.semiLimited, SemiLimited);

			resolved.limits.assign(limits.begin(), limits.end());
			resolved.done = true;

			for (const auto& name : resolved.missing) Logf("Ban lists: '{}': no card called '{}' in the library", list.name, name);
			return resolved;
		}
	}

	void Load()
	{
		std::string text;
		if (!ReadFile(text))
		{
			Log("Ban lists: no mods\\banlists.json, only the default list is available");
		}
		else
		{
			Json::Value root;
			if (!Json::Parse(text, root))
			{
				Log("Ban lists: mods\\banlists.json is not valid JSON, only the default list is available");
			}
			else
			{
				// A list of objects; also accept an object that holds that list
				const Json::Value* items = &root;
				if (root.IsObject())
				{
					for (const auto& [key, value] : root.Members())
					{
						if (value.IsArray()) { items = &value; break; }
					}
				}
				const auto& entries = items->Items();
				for (size_t i = 0; i < entries.size(); i++) ReadList(entries[i], i);
				Logf("Ban lists: {} list(s) read from mods\\banlists.json", gLists.size());
			}
		}

		{
			std::lock_guard lock(gApplyMutex);
			gResolved.resize(gLists.size() + 1);
		}

		// The list chosen last time; the game itself still starts with the default list
		const std::string& saved = GetConfig().banList;
		int selected = DefaultIndex;
		for (int i = 0; i < (int)gLists.size(); i++)
		{
			if (gLists[i].name == saved) { selected = i + 1; break; }
		}
		if (selected == DefaultIndex && !saved.empty() && Normalize(saved) != Normalize(DefaultName))
		{
			for (int i = 0; i < (int)gLists.size(); i++)
			{
				if (Normalize(gLists[i].name) == Normalize(saved)) { selected = i + 1; break; }
			}
			if (selected == DefaultIndex) Logf("Ban lists: the saved list '{}' is not in the file any more, using Default", saved);
		}
		gSelected = selected;
		gApplied = DefaultIndex;
	}

	std::vector<std::string> Names()
	{
		std::vector<std::string> names{ DefaultName };
		for (const auto& list : gLists) names.push_back(list.name);
		return names;
	}
	std::string Name(int index)
	{
		if (index <= DefaultIndex || index > (int)gLists.size()) return DefaultName;
		return gLists[index - 1].name;
	}

	int Selected()
	{
		return gSelected;
	}
	bool Select(int index)
	{
		if (index < 0 || index > (int)gLists.size()) return false;
		gSelected = index;
		SaveBanList(Name(index));
		Logf("Ban lists: selected '{}'", Name(index));
		return true;
	}

	std::string FingerprintSuffix(int index)
	{
		if (index <= DefaultIndex || index > (int)gLists.size()) return {};
		return gLists[index - 1].suffix;
	}

	std::string Apply(int index)
	{
		if (index < 0 || index > (int)gLists.size()) index = DefaultIndex;

		std::lock_guard lock(gApplyMutex);
		uint16_t* limits = Runtime::Registry::GetCardLimits();

		// The table as the loader and the other mods left it is the default list
		if (!gHaveDefault)
		{
			memcpy(gDefaultLimits, limits, sizeof(gDefaultLimits));
			gHaveDefault = true;
		}
		memcpy(limits, gDefaultLimits, sizeof(gDefaultLimits));
		gApplied = index;

		if (index == DefaultIndex)
		{
			Log("Ban lists: applied 'Default'");
			return "Ban list: Default.";
		}

		// A ban list is complete: every card it doesn't name is unlimited
		std::fill(limits, limits + LimitTableSize, (uint16_t)Unlimited);

		const Resolved& resolved = Resolve(index);
		for (const auto& [intID, limit] : resolved.limits) limits[intID] = limit;

		std::string name = Name(index);
		Logf("Ban lists: applied '{}' ({} cards, {} names not found)", name, resolved.limits.size(), resolved.missing.size());
		std::string summary = std::format("Ban list: {} ({} cards).", name, resolved.limits.size());
		if (!resolved.missing.empty())
		{
			summary += std::format(" {} name(s) not found in the library: ", resolved.missing.size());
			for (size_t i = 0; i < resolved.missing.size() && i < 5; i++) summary += (i ? ", " : "") + resolved.missing[i];
			if (resolved.missing.size() > 5) summary += ", ... (see PoCBrowser.log)";
		}
		return summary;
	}
	int Applied()
	{
		return gApplied;
	}
}
