#include "Actions.h"
#include <unordered_map>
#include <sstream>
#include <fstream>
#include "../../Engine/Structures/SummonParam.h"
#include "../../Engine/Structures/Duel.h"
#include "../../Engine/Structures/Card.h"
#include "../Patch/Library/Library.h"

namespace Runtime::Operations::Actions
{
	std::unordered_map<std::string, int> zoneSpriteCache;

	void AddZoneEffect(uint8_t side, uint8_t zone, uint16_t cardId, uint16_t effectPack)
	{
		uint16_t cardIntId = Engine::Functions::CardProperty::GetCardIntId(cardId);
		Engine::Functions::Action::QueueCommand((side << 15) | 0x86, cardIntId, (zone << 8) | side, effectPack);
	}
	void ChangeSelectionList(std::vector<uint32_t> dwordList, uint8_t flags)
	{
		*(uint8_t*)Engine::Addresses::Data::GameState::SELECTION_LIST_SIZE = dwordList.size();

		auto selectionList = (uint32_t*)Engine::Addresses::Data::GameState::SELECTION_LIST;
		auto selectionPickList = (uint16_t*)Engine::Addresses::Data::GameState::SELECTION_PICK_LIST;
		for (size_t i = 0; i < dwordList.size(); i++)
		{
			selectionList[i] = dwordList[i];
			selectionPickList[i] = flags;
		}
	}
	std::vector<uint32_t> GetSelectedItems()
	{
		auto selectionSize = *(uint8_t*)Engine::Addresses::Data::GameState::SELECTION_LIST_SIZE;
		auto selectionList = (uint32_t*)Engine::Addresses::Data::GameState::SELECTION_LIST;
		auto selectionPickList = (uint16_t*)Engine::Addresses::Data::GameState::SELECTION_PICK_LIST;
		
		std::vector<uint32_t> items;
		for (uint8_t i = 0; i < selectionSize; i++)
		{
			uint8_t pickSlot = selectionPickList[i] >> 8;
			if (pickSlot != 0)
			{
				items.push_back(selectionList[i]);
			}
		}
		return items;
	}
	int GetCardIndexFromLocation(uint8_t side, uint32_t cardDWORD, Shared::Types::Location location)
	{
		using namespace Shared::Types;

		if (location == Location::MONSTERZONE || location == Location::SPELLTRAPZONE || location == Location::FIELDZONE) return -1;

		uint32_t* list = nullptr;
		uint8_t listSize = 0;
		auto duel = Engine::Structures::Duel::getDuel();

		switch (location)
		{
		case Location::HAND:
			list = &duel->players[side].hand[0].fullValue;
			listSize = duel->players[side].cardsInHand;
			break;
		case Location::DECK:
			list = &duel->players[side].deck[0].fullValue;
			listSize = duel->players[side].cardsInDeck;
			break;
		case Location::GRAVE:
			list = &duel->players[side].grave[0].fullValue;
			listSize = duel->players[side].cardsInGrave;
			break;
		case Location::EXTRA:
			list = &duel->players[side].extra[0].fullValue;
			listSize = duel->players[side].cardsInExtra;
			break;
		case Location::BANISHED:
			list = &duel->players[side].banish[0].fullValue;
			listSize = duel->players[side].cardsInBanish;
			break;
		default:
			return -1;
		}

		for (uint8_t i = 0; i < listSize; i++)
		{
			if (list[i] == cardDWORD) return i;
		}

		return -1;
	}
	int GetCardIndexFromInstance(uint8_t side, uint16_t instance, Shared::Types::Location location)
	{
		using namespace Shared::Types;

		if (location == Location::MONSTERZONE || location == Location::SPELLTRAPZONE || location == Location::FIELDZONE) return -1;

		uint32_t* list = nullptr;
		uint8_t listSize = 0;
		auto duel = Engine::Structures::Duel::getDuel();

		switch (location)
		{
		case Location::HAND:
			list = &duel->players[side].hand[0].fullValue;
			listSize = duel->players[side].cardsInHand;
			break;
		case Location::DECK:
			list = &duel->players[side].deck[0].fullValue;
			listSize = duel->players[side].cardsInDeck;
			break;
		case Location::GRAVE:
			list = &duel->players[side].grave[0].fullValue;
			listSize = duel->players[side].cardsInGrave;
			break;
		case Location::EXTRA:
			list = &duel->players[side].extra[0].fullValue;
			listSize = duel->players[side].cardsInExtra;
			break;
		case Location::BANISHED:
			list = &duel->players[side].banish[0].fullValue;
			listSize = duel->players[side].cardsInBanish;
			break;
		default:
			return -1;
		}

		for (uint8_t i = 0; i < listSize; i++)
		{
			if (Engine::Structures::Card(list[i]).GetInstance() == instance) return i;
		}
		return -1;
	}
	int GetCardIndexFromContainer(uint8_t side, uint32_t cardDWORD, Shared::Types::Location& outLoc)
	{
		using namespace Shared::Types;
		Location locations[] = { Location::HAND, Location::DECK, Location::GRAVE, Location::EXTRA, Location::BANISHED };
		for (const auto& loc : locations)
		{
			int idx = GetCardIndexFromLocation(side, cardDWORD, loc);
			if (idx >= 0)
			{
				outLoc = loc;
				return idx;
			}
		}
		return -1;
	}
	int GetZoneIndex(uint8_t side, uint32_t cardDWORD)
	{
		auto duel = Engine::Structures::Duel::getDuel();

		for (uint8_t i = 0; i < 11; i++)
		{
			if (duel->players[side].cardZones[i].card.fullValue == cardDWORD) return i;
		}

		return -1;
	}
	void SummonFromHand(uint32_t* dword, uint8_t summoner,uint8_t side, uint8_t zone, uint8_t handIdx, bool attack, bool set, bool special)
	{
		uint32_t& summonParam = *(uint32_t*)Engine::Addresses::Data::GameState::SUMMON_PARAM;
		uint32_t& summonedCard = *(uint32_t*)Engine::Addresses::Data::GameState::SUMMONED_CARD;
		uint32_t& summonedDWORD = *(uint32_t*)Engine::Addresses::Data::GameState::SUMMONED_DWORD;
		uint16_t& summonType = *(uint16_t*)Engine::Addresses::Data::GameState::SUMMON_TYPE;
		uint16_t& summonFlags = *(uint16_t*)Engine::Addresses::Data::GameState::SUMMON_FLAGS;

		summonParam = summonParam & 0xffff0000;
		summonParam = summonParam | side | zone << 1 | handIdx << 6 | (attack ? 1 : 0) << 14 | (set ? 1 : 0) << 15;

		summonedCard = *dword & 0xfff;
		summonedDWORD = *dword;
		summonType = special ? 5 : 2;
		summonFlags = special ? (summonFlags & 0xfffb | 0x18) : (summonFlags & 0xffe7 | 4);

		Engine::Functions::Action::PayChainEnergy(summoner);
		Engine::Functions::Action::Summon();
	}
	int GetZoneSpriteIndex(const std::string filename)
	{
		std::string content;
		if (zoneSpriteCache.size() > 0)
		{
			if (auto it = zoneSpriteCache.find(filename); it != zoneSpriteCache.end())
			{
				return it->second;
			}
			else return -1;
		}
		else
		{
			const std::string path = "data/j/duel/card/card.txt";
			std::ifstream file(path);

			if (file.is_open())
			{
				std::string line;
				int index = -1;
				int i = 0;
				while (std::getline(file, line))
				{
					std::size_t pos = line.find(".bmp");
					if (pos != std::string::npos)
					{
						line.erase(pos + 4);
						zoneSpriteCache.emplace(line, i);
						if (line == filename)
						{
							index = i;
						}
						i++;
					}
				}
				return index;
			}
			else return -1;
		}
	}
	int GetEmptySpellTrapZone(uint8_t side)
	{
		auto duel = Engine::Structures::Duel::getDuel();
		for (size_t i = 5; i < 10; i++)
		{
			if (duel->players[side].cardZones[i].card.fullValue == 0) return i;
		}
		return -1;
	}
	int GetCardIdByName(const char* name)
	{
		for (uint16_t i = 0; i < Runtime::Patch::Library::gCollectionSize; i++)
		{
			const char* cardName = Engine::Functions::CardProperty::GetCardName(i);
			if (std::strncmp(cardName, name, 64) == 0)
			{
				return (uint16_t)Engine::Functions::CardProperty::GetCardId(i);
			}
		}
		return -1;
	}
}