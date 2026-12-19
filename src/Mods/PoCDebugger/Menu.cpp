#include "Menu.h"

#include <algorithm>
#include <cctype>
#include <cstdlib>
#include <iomanip>
#include <memory>
#include <iostream>
#include <sstream>

#include <Windows.h>
#include "YGO.h"

namespace DebugMenu
{
	// ------------------------------------------------------------------ Menu

	Menu::Menu(std::string title) : title_(std::move(title)) {}

	void Menu::Info(std::string text)
	{
		lines_.push_back({ Line::Kind::Info, std::move(text), nullptr });
	}
	void Menu::Header(std::string text)
	{
		lines_.push_back({ Line::Kind::Header, std::move(text), nullptr });
	}
	void Menu::Add(std::string label, std::function<void()> action)
	{
		lines_.push_back({ Line::Kind::Item, std::move(label), std::move(action) });
		itemCount_++;
	}
	size_t Menu::ItemCount() const
	{
		return itemCount_;
	}
	void Menu::Print(const std::string& exitLabel) const
	{
		std::cout << "\n=== " << title_ << " ===\n";

		size_t number = 1;
		for (const auto& line : lines_)
		{
			switch (line.kind)
			{
			case Line::Kind::Info:
				std::cout << "  " << line.text << "\n";
				break;
			case Line::Kind::Header:
				std::cout << "-- " << line.text << " --\n";
				break;
			case Line::Kind::Item:
				std::cout << std::setw(3) << number++ << ") " << line.text << "\n";
				break;
			}
		}
		std::cout << std::setw(3) << 0 << ") " << exitLabel << "\n";
	}
	void Menu::Invoke(size_t index) const
	{
		size_t current = 0;
		for (const auto& line : lines_)
		{
			if (line.kind != Line::Kind::Item) continue;
			if (current++ == index)
			{
				if (line.action) line.action();
				return;
			}
		}
	}

	// --------------------------------------------------------------- Helpers

	namespace
	{
		using Location = Shared::Types::Location;
		using Phase = Shared::Types::Phase;
		using Position = Shared::Types::Position;
		using Attribute = Shared::Types::Attribute;
		using CardType = Shared::Types::CardType;
		using CardSubType = Shared::Types::CardSubType;
		using DialogMode = Shared::Types::DialogMode;

		enum class Container { Hand, Deck, Grave, Extra, Banished };
		constexpr Container kContainers[] = { Container::Hand, Container::Deck, Container::Grave, Container::Extra, Container::Banished };

		bool g_goBack = false;
		// Set when an action ran and went back; not cleared by Run
		bool g_actionDone = false;

		// ---- input

		std::string Trim(const std::string& s)
		{
			const char* ws = " \t\r\n";
			size_t b = s.find_first_not_of(ws);
			if (b == std::string::npos) return "";
			size_t e = s.find_last_not_of(ws);
			return s.substr(b, e - b + 1);
		}
		// Accepts decimal or 0x-prefixed hex
		bool ParseInt(const std::string& text, long& out)
		{
			std::string t = Trim(text);
			if (t.empty()) return false;

			int base = 10;
			bool negative = t[0] == '-';
			size_t start = negative ? 1 : 0;
			if (t.size() > start + 2 && t[start] == '0' && (t[start + 1] == 'x' || t[start + 1] == 'X')) base = 16;

			char* end = nullptr;
			out = std::strtol(t.c_str(), &end, base);
			return end != t.c_str() && *end == '\0';
		}
		bool ReadLine(std::string& line)
		{
			return static_cast<bool>(std::getline(std::cin, line));
		}
		// Reads the answer to a prompt, then erases the prompt line from the console
		bool ReadAnswer(std::string& line)
		{
			bool ok = ReadLine(line);
			std::cout << "\x1b[1A\x1b[2K";
			return ok;
		}
		// Returns false when cancelled (empty line) or invalid
		bool AskInt(const char* prompt, long min, long max, long& out)
		{
			std::cout << prompt << " [" << min << "-" << max << ", empty = cancel]: ";
			std::string line;
			if (!ReadAnswer(line)) return false;
			if (Trim(line).empty())
			{
				std::cout << "Cancelled.\n";
				return false;
			}
			if (!ParseInt(line, out) || out < min || out > max)
			{
				std::cout << "Invalid value.\n";
				return false;
			}
			return true;
		}
		bool AskCardId(long& out)
		{
			return AskInt("Card ID (decimal or 0x..)", 0, 4095, out);
		}
		// Empty line = default
		bool AskFlag(const char* prompt, bool defaultValue)
		{
			std::cout << prompt << (defaultValue ? " [Y/n]: " : " [y/N]: ");
			std::string line;
			if (!ReadAnswer(line)) return defaultValue;
			line = Trim(line);
			if (line.empty()) return defaultValue;
			char c = line[0];
			if (c == 'y' || c == 'Y' || c == '1') return true;
			if (c == 'n' || c == 'N' || c == '0') return false;
			return defaultValue;
		}
		bool AskText(const char* prompt, std::string& out)
		{
			std::cout << prompt << " [empty = cancel]: ";
			if (!ReadAnswer(out)) return false;
			out = Trim(out);
			if (out.empty())
			{
				std::cout << "Cancelled.\n";
				return false;
			}
			return true;
		}
		void Done()
		{}
		void DoneAndBack()
		{
			g_goBack = true;
			g_actionDone = true;
		}

		// ---- formatting

		std::string Hex(uint32_t value)
		{
			std::ostringstream s;
			s << "0x" << std::hex << value;
			return s.str();
		}
		const char* PhaseName(Phase phase)
		{
			switch (phase)
			{
			case Phase::DrawPhase: return "Draw Phase";
			case Phase::StandbyPhase: return "Standby Phase";
			case Phase::MainPhase: return "Main Phase 1";
			case Phase::BattlePhase: return "Battle Phase";
			case Phase::MainPhase2: return "Main Phase 2";
			case Phase::EndPhase: return "End Phase";
			}
			return "?";
		}
		const char* AttributeName(Attribute attribute)
		{
			switch (attribute)
			{
			case Attribute::DEVINE: return "DIVINE";
			case Attribute::LIGHT: return "LIGHT";
			case Attribute::DARK: return "DARK";
			case Attribute::WATER: return "WATER";
			case Attribute::FIRE: return "FIRE";
			case Attribute::EARTH: return "EARTH";
			case Attribute::WIND: return "WIND";
			}
			return "?";
		}
		const char* SubTypeName(CardSubType subType)
		{
			switch (subType)
			{
			case CardSubType::NORMAL: return "Normal";
			case CardSubType::EFFECT: return "Effect";
			case CardSubType::FUSION: return "Fusion";
			case CardSubType::RITUAL: return "Ritual";
			}
			return "?";
		}
		const char* TypeName(CardType type)
		{
			switch (type)
			{
			case CardType::Dragon: return "Dragon";
			case CardType::Zombie: return "Zombie";
			case CardType::Fiend: return "Fiend";
			case CardType::Pyro: return "Pyro";
			case CardType::SeaSerpent: return "Sea Serpent";
			case CardType::Rock: return "Rock";
			case CardType::Machine: return "Machine";
			case CardType::Fish: return "Fish";
			case CardType::Dinosaur: return "Dinosaur";
			case CardType::Insect: return "Insect";
			case CardType::Beast: return "Beast";
			case CardType::BeastWarrior: return "Beast-Warrior";
			case CardType::Plant: return "Plant";
			case CardType::Aqua: return "Aqua";
			case CardType::Warrior: return "Warrior";
			case CardType::WingedBeast: return "Winged Beast";
			case CardType::Fairy: return "Fairy";
			case CardType::Spellcaster: return "Spellcaster";
			case CardType::Thunder: return "Thunder";
			case CardType::Reptile: return "Reptile";
			case CardType::Trap: return "Trap";
			case CardType::Spell: return "Spell";
			}
			return "?";
		}
		bool IsMonster(CardType type)
		{
			return type != CardType::Spell && type != CardType::Trap;
		}
		const char* ContainerName(Container c)
		{
			switch (c)
			{
			case Container::Hand: return "Hand";
			case Container::Deck: return "Deck";
			case Container::Grave: return "Graveyard";
			case Container::Extra: return "Extra Deck";
			case Container::Banished: return "Banished";
			}
			return "?";
		}
		Location ContainerLocation(Container c)
		{
			switch (c)
			{
			case Container::Hand: return Location::HAND;
			case Container::Deck: return Location::DECK;
			case Container::Grave: return Location::GRAVE;
			case Container::Extra: return Location::EXTRA;
			case Container::Banished: return Location::BANISHED;
			}
			return Location::HAND;
		}
		std::string SafeName(YGO::Card& card)
		{
			const char* name = card.name();
			return name ? name : "?";
		}
		// Card name in the color of its frame
		std::string ColoredName(YGO::Card& card)
		{
			int r = 211, g = 178, b = 126; // Normal
			CardType type = card.cardType();
			if (type == CardType::Spell) { r = 0; g = 137; b = 108; }
			else if (type == CardType::Trap) { r = 181; g = 90; b = 142; }
			else if (card.IsSynchro()) { r = 241; g = 236; b = 235; }
			else
			{
				switch (card.subType())
				{
				case CardSubType::EFFECT: r = 187; g = 109; b = 61; break;
				case CardSubType::FUSION: r = 167; g = 133; b = 188; break;
				case CardSubType::RITUAL: r = 60; g = 141; b = 204; break;
				default: break;
				}
			}
			return "\x1b[38;2;" + std::to_string(r) + ";" + std::to_string(g) + ";" + std::to_string(b) + "m" + SafeName(card) + "\x1b[0m";
		}
		std::string YesNo(bool value)
		{
			return value ? "yes" : "no";
		}
		std::string ZoneName(int zone)
		{
			if (zone < 5) return "Monster Zone " + std::to_string(zone + 1);
			if (zone < 10) return "Spell/Trap Zone " + std::to_string(zone - 4);
			return "Field Spell Zone";
		}
		std::string PlayerLabel(uint8_t side)
		{
			YGO::Player player = YGO::Duel::getPlayer(side);
			std::ostringstream s;
			s << "Player " << int(side) << "  LP " << player.LP();
			if (player.isAI()) s << " [AI]";
			if (player.isLocal()) s << " [Local]";
			if (player.isTurnPlayer()) s << " [Turn]";
			return s.str();
		}
		std::string ZoneLabel(uint8_t side, int zoneIdx)
		{
			YGO::Zone zone = YGO::Duel::getPlayer(side).zone((uint8_t)zoneIdx);
			std::string label = ZoneName(zoneIdx) + ": ";
			if (zone.isEmpty()) return label + "(empty)";

			YGO::Card card = zone.card();
			label += ColoredName(card);
			if (!zone.faceUp()) label += zoneIdx < 5 ? " [Set]" : " [Face-down]";
			else if (zoneIdx < 5) label += zone.position() == Position::Attack ? " [ATK]" : " [DEF]";
			return label;
		}

		// ---- container access

		int CountOf(YGO::Player& player, Container c)
		{
			switch (c)
			{
			case Container::Hand: return player.cardsInHand();
			case Container::Deck: return player.cardsInDeck();
			case Container::Grave: return player.cardsInGrave();
			case Container::Extra: return player.cardsInExtra();
			case Container::Banished: return player.cardsInBanish();
			}
			return 0;
		}
		YGO::Card GetCard(YGO::Player& player, Container c, int index)
		{
			switch (c)
			{
			case Container::Hand: return player.hand((uint8_t)index);
			case Container::Deck: return player.deck((uint8_t)index);
			case Container::Grave: return player.grave((uint8_t)index);
			case Container::Extra: return player.extra((uint8_t)index);
			case Container::Banished: return player.banish((uint8_t)index);
			}
			return player.hand(0);
		}

		// inGame = false for a card that only exists as an ID (no instance or owner)
		void AddCardInfo(Menu& m, YGO::Card& card, bool inGame = true)
		{
			CardType type = card.cardType();

			m.Info("Name: " + SafeName(card));
			m.Info("Card ID: " + std::to_string(card.id()) + " (" + Hex(card.id()) + ")  Internal ID: " + std::to_string(card.intId()));
			if (inGame) m.Info("Instance: " + std::to_string(card.instance()) + "  Owner: Player " + std::to_string(card.owner()));
			if (IsMonster(type))
			{
				m.Info(std::string("Type: ") + TypeName(type) + " / " + SubTypeName(card.subType()) + "  Attribute: " + AttributeName(card.attribute()));
				m.Info("Level: " + std::to_string(card.level()) + "  Base ATK/DEF: " + std::to_string(card.defaultATK()) + " / " + std::to_string(card.defaultDEF()));
				m.Info("Flip: " + YesNo(card.IsFlip()) + "  Spirit: " + YesNo(card.IsSpirit()) + "  Tuner: " + YesNo(card.IsTuner()) +
					"  Synchro: " + YesNo(card.IsSynchro()) + "  Can be summoned by effect: " + YesNo(card.CanBeSummonedByEffect()));
			}
			else
			{
				m.Info(std::string("Type: ") + TypeName(type));
			}
			const char* text = card.description();
			if (text && *text) m.Info(std::string("Text: ") + text);
		}

		// -------------------------------------------------------------- Menus

		void CardMenu(uint8_t side, Container container, int index);
		void ContainerMenu(uint8_t side, Container container);
		void AllCardsMenu(uint8_t side);
		void CardByIdMenu(uint8_t side, uint16_t intId);
		void ZoneMenu(uint8_t side, int zoneIdx);
		void PlayerMenu(uint8_t side);

		void AddSummonFunctions(Menu& m, uint8_t side, Container container, int index)
		{
			m.Add("Special summon (choose position)", [=] {
				YGO::Player p = YGO::Duel::getPlayer(side);
				GetCard(p, container, index).SpecialSummon(side, false);
				DoneAndBack();
				});
			m.Add("Special summon in Attack Position", [=] {
				YGO::Player p = YGO::Duel::getPlayer(side);
				GetCard(p, container, index).SpecialSummon(side, Position::Attack, false);
				DoneAndBack();
				});
			m.Add("Special summon in Defense Position", [=] {
				YGO::Player p = YGO::Duel::getPlayer(side);
				GetCard(p, container, index).SpecialSummon(side, Position::Defense, false);
				DoneAndBack();
				});
			m.Add("Special summon face-down (Set)", [=] {
				YGO::Player p = YGO::Duel::getPlayer(side);
				GetCard(p, container, index).SpecialSummon(side, Position::Defense, true);
				DoneAndBack();
				});
		}
		void AddMoveFunctions(Menu& m, uint8_t side, Container container, int index)
		{
			struct Target { const char* label; Location location; };
			const Target targets[] = {
				{ "Move to hand", Location::HAND },
				{ "Move to graveyard", Location::GRAVE },
				{ "Move to banished", Location::BANISHED },
			};
			for (const auto& target : targets)
			{
				if (target.location == ContainerLocation(container)) continue;
				Location destination = target.location;
				m.Add(target.label, [=] {
					YGO::Player p = YGO::Duel::getPlayer(side);
					GetCard(p, container, index).Move(destination);
					DoneAndBack();
					});
			}
			if (container != Container::Deck)
			{
				m.Add("Move to top of the deck", [=] {
					YGO::Player p = YGO::Duel::getPlayer(side);
					GetCard(p, container, index).MoveToDeck(true);
					DoneAndBack();
					});
				m.Add("Move to bottom of the deck", [=] {
					YGO::Player p = YGO::Duel::getPlayer(side);
					GetCard(p, container, index).MoveToDeck(false);
					DoneAndBack();
					});
			}
		}

		void CardMenu(uint8_t side, Container container, int index)
		{
			std::string title = std::string(ContainerName(container)) + " [" + std::to_string(index) + "] of Player " + std::to_string(side);
			Run(title, [=](Menu& m) {
				YGO::Player player = YGO::Duel::getPlayer(side);
				if (index >= CountOf(player, container))
				{
					m.Info("This card is no longer in the " + std::string(ContainerName(container)) + ".");
					return;
				}

				YGO::Card card = GetCard(player, container, index);
				AddCardInfo(m, card);
				if (container == Container::Grave) m.Info(std::string("Can be revived: ") + (card.CanBeRevived() ? "yes" : "no"));

				m.Header("Functions");
				if (container == Container::Hand)
				{
					m.Add("Normal summon", [=] {
						YGO::Player p = YGO::Duel::getPlayer(side);
						GetCard(p, container, index).NormalSummon(false);
						DoneAndBack();
						});
					m.Add("Normal set", [=] {
						YGO::Player p = YGO::Duel::getPlayer(side);
						GetCard(p, container, index).NormalSummon(true);
						DoneAndBack();
						});
					m.Add("Special summon from hand (inherent summon)", [=] {
						bool attack = AskFlag("Attack Position? (no = Defense)", true);
						bool toOpponent = AskFlag("Summon to the opponent's field?", false);
						YGO::Player p = YGO::Duel::getPlayer(side);
						GetCard(p, container, index).SpecialSummonFromHand(attack ? Position::Attack : Position::Defense, toOpponent);
						DoneAndBack();
						});
					m.Add("Reveal to the opponent", [=] {
						YGO::Player p = YGO::Duel::getPlayer(side);
						GetCard(p, container, index).Reveal();
						DoneAndBack();
						});
				}
				AddSummonFunctions(m, side, container, index);
				AddMoveFunctions(m, side, container, index);
				m.Add("Equip to a monster on the field", [=] {
					long targetSide, targetZone;
					if (!AskInt("Monster's side (player)", 0, 1, targetSide)) return;
					if (!AskInt("Monster zone", 0, 4, targetZone)) return;

					YGO::Zone target = YGO::Duel::getPlayer((uint8_t)targetSide).zone((uint8_t)targetZone);
					if (target.isEmpty())
					{
						std::cout << "That zone is empty.\n";
						return;
					}
					bool toZoneSide = AskFlag("Place the card on the monster's side?", true);

					YGO::Player p = YGO::Duel::getPlayer(side);
					target.Equip(GetCard(p, container, index), toZoneSide);
					DoneAndBack();
					});
				m.Add("Target (stores into the current effect block)", [=] {
					YGO::Player p = YGO::Duel::getPlayer(side);
					GetCard(p, container, index).Target();
					Done();
					});
				m.Add("Invoke the card's effect", [=] {
					YGO::Player p = YGO::Duel::getPlayer(side);
					GetCard(p, container, index).InvokeEffect();
					Done();
					});
				m.Add("Change card ID", [=] {
					long id;
					if (!AskCardId(id)) return;
					YGO::Player p = YGO::Duel::getPlayer(side);
					GetCard(p, container, index).ChangeID((uint16_t)id);
					Done();
					});
				});
		}

		void ContainerMenu(uint8_t side, Container container)
		{
			Run(std::string(ContainerName(container)) + " of Player " + std::to_string(side), [=](Menu& m) {
				YGO::Player player = YGO::Duel::getPlayer(side);
				int count = CountOf(player, container);

				m.Info(std::to_string(count) + " card(s)");
				for (int i = 0; i < count; i++)
				{
					YGO::Card card = GetCard(player, container, i);
					m.Add(ColoredName(card) + " (" + std::to_string(card.id()) + ")", [=] {
						YGO::Player p = YGO::Duel::getPlayer(side);
						int before = CountOf(p, container);

						g_actionDone = false;
						CardMenu(side, container, i);
						if (g_actionDone)
						{
							g_actionDone = false;
							// Moves and summons are queued in the game; wait until the card has left (up to 1 s)
							for (int t = 0; t < 20 && CountOf(p, container) == before; t++) Sleep(50);
						}
						});
				}
				});
		}

		// ---- all cards (by ID)

		struct CardEntry
		{
			uint16_t intId;
			uint16_t id;
			std::string name;
		};
		std::string Lower(std::string s)
		{
			for (char& c : s) c = (char)std::tolower((unsigned char)c);
			return s;
		}
		// A card that only exists as an internal ID, for reading its properties
		YGO::Card ProbeCard(uint32_t& dword, uint8_t side)
		{
			return YGO::Card(&dword, side, Location::DECK);
		}
		// Every card in the library, sorted by name. Built once.
		const std::vector<CardEntry>& AllCards()
		{
			static std::vector<CardEntry> cards;
			if (!cards.empty()) return cards;

			// Unused card IDs map to internal ID 0 (card ID 0), so they return the same name pointer
			const char* idZeroName = YGO::Card::name((uint16_t)0);
			size_t valid = 1; // card ID 0 itself
			for (uint32_t id = 1; id < 4096; id++)
			{
				const char* name = YGO::Card::name((uint16_t)id);
				if (name && *name && name != idZeroName) valid++;
			}

			// Walk the internal IDs until every card is found, so nothing past the library is read
			for (uint32_t intId = 0; intId < 4096 && cards.size() < valid; intId++)
			{
				uint16_t id = YGO::Card::id((uint16_t)intId);
				if (id >= 4096) continue;

				uint32_t dword = intId;
				YGO::Card card = ProbeCard(dword, 0);
				const char* name = card.name();
				// Only keep it when the card ID maps back to this internal ID
				if (!name || !*name || name != YGO::Card::name(id)) continue;
				cards.push_back({ (uint16_t)intId, id, name });
			}

			std::sort(cards.begin(), cards.end(), [](const CardEntry& a, const CardEntry& b) {
				std::string la = Lower(a.name), lb = Lower(b.name);
				if (la != lb) return la < lb;
				return a.id < b.id;
				});
			return cards;
		}

		// Turns the top card of the deck into the card. False if the deck is empty.
		bool TopCardAs(YGO::Player& p, uint16_t id)
		{
			if (p.cardsInDeck() == 0)
			{
				std::cout << "The deck is empty.\n";
				return false;
			}
			p.deck(0).ChangeID(id);
			return true;
		}
		// Turns the top card of the deck into the card and draws it.
		// Returns the hand index of the drawn card, or -1.
		int DrawCardById(uint8_t side, uint16_t id)
		{
			YGO::Player p = YGO::Duel::getPlayer(side);
			int before = p.cardsInHand();
			if (!TopCardAs(p, id)) return -1;
			p.Draw();

			// The draw is queued in the game; wait until it lands (up to 1 s)
			for (int t = 0; t < 20 && p.cardsInHand() == before; t++) Sleep(50);
			if (p.cardsInHand() == before)
			{
				std::cout << "The card hasn't reached the hand yet.\n";
				return -1;
			}
			for (int i = p.cardsInHand() - 1; i >= 0; i--)
			{
				if (p.hand((uint8_t)i).id() == id) return i;
			}
			std::cout << "The drawn card wasn't found in the hand.\n";
			return -1;
		}

		void CardByIdMenu(uint8_t side, uint16_t intId)
		{
			uint16_t id = YGO::Card::id(intId);
			Run(std::string(YGO::Card::name(id)) + " (" + std::to_string(id) + ") for Player " + std::to_string(side), [=](Menu& m) {
				uint32_t dword = intId;
				YGO::Card card = ProbeCard(dword, side);
				AddCardInfo(m, card, false);
				m.Info("Every function turns the top card of the deck into this card first.");

				m.Header("Hand");
				m.Add("Add to hand", [=] {
					YGO::Player p = YGO::Duel::getPlayer(side);
					if (!TopCardAs(p, id)) return;
					p.Draw();
					DoneAndBack();
					});
				m.Add("Normal summon (adds it to the hand first)", [=] {
					int idx = DrawCardById(side, id);
					if (idx < 0) return;
					YGO::Duel::getPlayer(side).hand((uint8_t)idx).NormalSummon(false);
					DoneAndBack();
					});
				m.Add("Normal set (adds it to the hand first)", [=] {
					int idx = DrawCardById(side, id);
					if (idx < 0) return;
					YGO::Duel::getPlayer(side).hand((uint8_t)idx).NormalSummon(true);
					DoneAndBack();
					});
				m.Add("Special summon from hand (inherent summon, adds it to the hand first)", [=] {
					bool attack = AskFlag("Attack Position? (no = Defense)", true);
					bool toOpponent = AskFlag("Summon to the opponent's field?", false);
					int idx = DrawCardById(side, id);
					if (idx < 0) return;
					YGO::Duel::getPlayer(side).hand((uint8_t)idx).SpecialSummonFromHand(attack ? Position::Attack : Position::Defense, toOpponent);
					DoneAndBack();
					});
				m.Add("Reveal to the opponent (adds it to the hand first)", [=] {
					int idx = DrawCardById(side, id);
					if (idx < 0) return;
					YGO::Duel::getPlayer(side).hand((uint8_t)idx).Reveal();
					DoneAndBack();
					});

				m.Header("Functions");
				m.Add("Special summon (choose position)", [=] {
					YGO::Player p = YGO::Duel::getPlayer(side);
					if (!TopCardAs(p, id)) return;
					p.deck(0).SpecialSummon(side, false);
					DoneAndBack();
					});
				m.Add("Special summon in Attack Position", [=] {
					YGO::Player p = YGO::Duel::getPlayer(side);
					if (!TopCardAs(p, id)) return;
					p.deck(0).SpecialSummon(side, Position::Attack, false);
					DoneAndBack();
					});
				m.Add("Special summon in Defense Position", [=] {
					YGO::Player p = YGO::Duel::getPlayer(side);
					if (!TopCardAs(p, id)) return;
					p.deck(0).SpecialSummon(side, Position::Defense, false);
					DoneAndBack();
					});
				m.Add("Special summon face-down (Set)", [=] {
					YGO::Player p = YGO::Duel::getPlayer(side);
					if (!TopCardAs(p, id)) return;
					p.deck(0).SpecialSummon(side, Position::Defense, true);
					DoneAndBack();
					});
				m.Add("Move to graveyard", [=] {
					YGO::Player p = YGO::Duel::getPlayer(side);
					if (!TopCardAs(p, id)) return;
					p.deck(0).Move(Location::GRAVE);
					DoneAndBack();
					});
				m.Add("Move to banished", [=] {
					YGO::Player p = YGO::Duel::getPlayer(side);
					if (!TopCardAs(p, id)) return;
					p.deck(0).Move(Location::BANISHED);
					DoneAndBack();
					});
				m.Add("Put on top of the deck", [=] {
					YGO::Player p = YGO::Duel::getPlayer(side);
					if (!TopCardAs(p, id)) return;
					DoneAndBack();
					});
				m.Add("Put on the bottom of the deck", [=] {
					YGO::Player p = YGO::Duel::getPlayer(side);
					if (p.cardsInDeck() == 0)
					{
						std::cout << "The deck is empty.\n";
						return;
					}
					p.deck((uint8_t)(p.cardsInDeck() - 1)).ChangeID(id);
					DoneAndBack();
					});
				m.Add("Equip to a monster on the field", [=] {
					long targetSide, targetZone;
					if (!AskInt("Monster's side (player)", 0, 1, targetSide)) return;
					if (!AskInt("Monster zone", 0, 4, targetZone)) return;

					YGO::Zone target = YGO::Duel::getPlayer((uint8_t)targetSide).zone((uint8_t)targetZone);
					if (target.isEmpty())
					{
						std::cout << "That zone is empty.\n";
						return;
					}
					bool toZoneSide = AskFlag("Place the card on the monster's side?", true);

					YGO::Player p = YGO::Duel::getPlayer(side);
					if (!TopCardAs(p, id)) return;
					target.Equip(p.deck(0), toZoneSide);
					DoneAndBack();
					});
				m.Add("Target (stores into the current effect block)", [=] {
					YGO::Player p = YGO::Duel::getPlayer(side);
					if (!TopCardAs(p, id)) return;
					p.deck(0).Target();
					Done();
					});
				m.Add("Invoke the card's effect", [=] {
					YGO::Player p = YGO::Duel::getPlayer(side);
					if (!TopCardAs(p, id)) return;
					p.deck(0).InvokeEffect();
					Done();
					});
				});
		}

		void AllCardsMenu(uint8_t side)
		{
			auto filter = std::make_shared<std::string>();

			// Ask straight away, so a long list isn't printed for nothing
			std::cout << "Part of the name to filter by [empty = show all]: ";
			std::string first;
			if (ReadAnswer(first)) *filter = Lower(Trim(first));

			Run("All cards for Player " + std::to_string(side), [=](Menu& m) {
				const auto& cards = AllCards();

				m.Add("Filter by name" + (filter->empty() ? std::string(" (none)") : " (current: \"" + *filter + "\")"), [=] {
					std::cout << "Part of the name [empty = show all]: ";
					std::string line;
					if (!ReadAnswer(line)) return;
					*filter = Lower(Trim(line));
					});

				size_t shown = 0;
				for (const auto& entry : cards)
				{
					if (!filter->empty() && Lower(entry.name).find(*filter) == std::string::npos) continue;
					shown++;

					uint32_t dword = entry.intId;
					YGO::Card card = ProbeCard(dword, side);
					uint16_t intId = entry.intId;
					m.Add(ColoredName(card) + " (" + std::to_string(entry.id) + ")", [=] {
						CardByIdMenu(side, intId);
						});
				}
				m.Info(std::to_string(shown) + " of " + std::to_string(cards.size()) + " card(s)" +
					(filter->empty() ? "" : "  |  filter: \"" + *filter + "\"") + "  |  1 = change the filter");
				});
		}

		void ZoneMenu(uint8_t side, int zoneIdx)
		{
			Run(ZoneName(zoneIdx) + " of Player " + std::to_string(side), [=](Menu& m) {
				YGO::Player player = YGO::Duel::getPlayer(side);
				YGO::Zone zone = player.zone((uint8_t)zoneIdx);
				if (zone.isEmpty())
				{
					m.Info("(empty)");
					return;
				}

				YGO::Card card = zone.card();
				bool monsterZone = zoneIdx < 5;

				AddCardInfo(m, card);
				m.Info(std::string("State: ") + (zone.faceUp() ? "face-up" : "face-down") +
					(monsterZone ? (zone.position() == Position::Attack ? ", Attack Position" : ", Defense Position") : ""));
				if (monsterZone) m.Info("Current ATK/DEF: " + std::to_string(zone.currentATK()) + " / " + std::to_string(zone.currentDEF()));
				m.Info("Turn counters: " + std::to_string(zone.turnCounters()) + "  Death counters: " + std::to_string(zone.deathCounters()));
				m.Info("Zone effects: " + std::to_string(zone.effectCount()) + "  Effect used this turn: " + (zone.UsedEffectThisTurn() ? "yes" : "no") + "  Negated: " + (zone.IsNegated() ? "yes" : "no"));
				for (uint8_t i = 0; i < zone.effectCount(); i++)
				{
					auto effect = zone.effect(i);
					if (effect.type != YGO::ZoneEffectType::Permanent && effect.type != YGO::ZoneEffectType::Temporary) continue;

					std::string line = "  [" + std::to_string(i) + "] ";
					if (effect.type == YGO::ZoneEffectType::Temporary) line += "Temporary (" + std::to_string(effect.duration) + " turn(s))";
					else if (effect.type == YGO::ZoneEffectType::Permanent) line += "Permanent (param " + std::to_string(effect.param) + ")";
					else line += "Unknown";

					const char* source = YGO::Card::name(effect.sourceID);
					line += " from " + std::string(source ? source : "?") + " (" + std::to_string(effect.sourceID) + ")";
					m.Info(line);
				}
				if (monsterZone) m.Info("Attacked this turn: " + YesNo(zone.AttackedThisTurn()) +
					"  Summoned this turn (Spirits only): " + YesNo(zone.WasSummonedThisTurn()));
				m.Info("Can be targeted: " + YesNo(zone.CanBeTargeted()));

				m.Header("Functions");
				if (monsterZone)
				{
					m.Add("Set (ATK -> DEF, DEF -> face-down)", [=] {
						YGO::Duel::getPlayer(side).zone((uint8_t)zoneIdx).Set();
						Done();
						});
					m.Add("Change position (ATK <-> DEF, keeps face-up/face-down)", [=] {
						YGO::Duel::getPlayer(side).zone((uint8_t)zoneIdx).TogglePosition();
						Done();
						});
				}
				m.Add("Flip face-up (with flip trigger)", [=] {
					YGO::Duel::getPlayer(side).zone((uint8_t)zoneIdx).Flip(true);
					Done();
					});
				m.Add("Flip face-up (no flip trigger)", [=] {
					YGO::Duel::getPlayer(side).zone((uint8_t)zoneIdx).Flip(false);
					Done();
					});
				m.Add("Toggle face-up / face-down", [=] {
					YGO::Duel::getPlayer(side).zone((uint8_t)zoneIdx).ToggleFaceUp(true);
					Done();
					});

				m.Add("Destroy (send to graveyard)", [=] {
					YGO::Duel::getPlayer(side).zone((uint8_t)zoneIdx).Destroy();
					DoneAndBack();
					});
				m.Add("Send to graveyard (not destroyed)", [=] {
					YGO::Duel::getPlayer(side).zone((uint8_t)zoneIdx).ToGrave();
					DoneAndBack();
					});
				m.Add("Banish", [=] {
					YGO::Duel::getPlayer(side).zone((uint8_t)zoneIdx).Banish();
					DoneAndBack();
					});
				if (monsterZone)
				{
					m.Add("Tribute", [=] {
						YGO::Duel::getPlayer(side).zone((uint8_t)zoneIdx).Tribute();
						DoneAndBack();
						});
				}
				m.Add("Send to a chosen location (choose destroy or not)", [=] {
					long dest;
					std::cout << "1) Graveyard  2) Banished  3) Hand  4) Deck\n";
					if (!AskInt("Destination", 1, 4, dest)) return;
					bool destroy = AskFlag("Count it as destroyed?", false);

					static const Location destinations[] = { Location::GRAVE, Location::BANISHED, Location::HAND, Location::DECK };
					YGO::Duel::getPlayer(side).zone((uint8_t)zoneIdx).ToDestination(destinations[dest - 1], destroy);
					DoneAndBack();
					});
				m.Add("Mark (see Duel functions)", [=] {
					YGO::Duel::getPlayer(side).zone((uint8_t)zoneIdx).Mark();
					Done();
					});
				m.Add("Flash the card's portrait", [=] {
					YGO::Duel::getPlayer(side).zone((uint8_t)zoneIdx).card().FlashPortrait();
					Done();
					});
				m.Add("Target (stores into the current effect block)", [=] {
					YGO::Duel::getPlayer(side).zone((uint8_t)zoneIdx).Target();
					Done();
					});
				m.Add("Invoke the card's effect", [=] {
					YGO::Duel::getPlayer(side).zone((uint8_t)zoneIdx).card().InvokeEffect();
					Done();
					});
				m.Add("Return to hand (Extra Deck for Fusions)", [=] {
					YGO::Duel::getPlayer(side).zone((uint8_t)zoneIdx).ToHand();
					DoneAndBack();
					});

				m.Add("Return to top of the deck", [=] {
					YGO::Duel::getPlayer(side).zone((uint8_t)zoneIdx).ToDeck(true);
					DoneAndBack();
					});
				m.Add("Return to bottom of the deck", [=] {
					YGO::Duel::getPlayer(side).zone((uint8_t)zoneIdx).ToDeck(false);
					DoneAndBack();
					});
				m.Add("Shuffle into the deck", [=] {
					YGO::Duel::getPlayer(side).zone((uint8_t)zoneIdx).ShuffleIntoDeck();
					DoneAndBack();
					});
				m.Add("Add once-per-turn flag", [=] {
					YGO::Duel::getPlayer(side).zone((uint8_t)zoneIdx).AddOncePerTurnFlag();
					Done();
					});
				m.Add("Negate until the end of the turn", [=] {
					YGO::Duel::getPlayer(side).zone((uint8_t)zoneIdx).Negate(true);
					Done();
					});
				m.Add("Negate permanently", [=] {
					YGO::Duel::getPlayer(side).zone((uint8_t)zoneIdx).Negate(false);
					Done();
					});
				m.Add("Add a zone effect", [=] {
					long kind, id, value = 0;
					if (!AskInt("Type (0 Permanent, 1 Temporary)", 0, 1, kind)) return;
					if (!AskCardId(id)) return;
					if (kind == 0 && !AskInt("Param", 0, 255, value)) return;
					if (kind == 1 && !AskInt("Duration (turns)", 1, 16, value)) return;

					YGO::Zone z = YGO::Duel::getPlayer(side).zone((uint8_t)zoneIdx);
					if (kind == 0) { YGO::ZoneEffect e = YGO::ZoneEffect::PermanentEffect((uint16_t)id, (uint8_t)value); z.AddEffect(e); }
					else { YGO::ZoneEffect e = YGO::ZoneEffect::TemporaryEffect((uint16_t)id, (uint8_t)value); z.AddEffect(e); }
					Done();
					});
				m.Add("Remove a zone effect", [=] {
					YGO::Zone z = YGO::Duel::getPlayer(side).zone((uint8_t)zoneIdx);
					if (z.effectCount() == 0)
					{
						std::cout << "There are no zone effects.\n";
						return;
					}
					long idx;
					if (!AskInt("Effect index", 0, z.effectCount() - 1, idx)) return;
					auto effect = z.effect((uint8_t)idx);
					if (effect.type == YGO::ZoneEffectType::Permanent || effect.type == YGO::ZoneEffectType::Temporary) z.RemoveEffect(effect);
					Done();
					});
				m.Add("Add a custom counter", [=] {
					std::string name;
					if (!AskText("Counter name (uses <name>_counter.bmp)", name)) return;
					YGO::Duel::getPlayer(side).zone((uint8_t)zoneIdx).AddCustomCounter(name.c_str());
					Done();
					});
				m.Add("Remove a custom counter", [=] {
					std::string name;
					if (!AskText("Counter name (uses <name>_counter.bmp)", name)) return;
					YGO::Duel::getPlayer(side).zone((uint8_t)zoneIdx).RemoveCustomCounter(name.c_str());
					Done();
					});
				m.Add("Check: custom counter count", [=] {
					std::string name;
					if (!AskText("Counter name (uses <name>_counter.bmp)", name)) return;
					std::cout << "Counters: " << int(YGO::Duel::getPlayer(side).zone((uint8_t)zoneIdx).GetCustomCounter(name.c_str())) << "\n";
					});
				if (monsterZone)
				{
					m.Add("Reset 'attacked this turn' (can attack again)", [=] {
						YGO::Duel::getPlayer(side).zone((uint8_t)zoneIdx).ResetAttackedThisTurn();
						Done();
						});
					m.Add("Mark for tribute", [=] {
						YGO::Duel::getPlayer(side).zone((uint8_t)zoneIdx).MarkForTribute();
						Done();
						});
					m.Add("Mark for fusion", [=] {
						YGO::Duel::getPlayer(side).zone((uint8_t)zoneIdx).MarkForFusion();
						Done();
						});
					m.Add("Check: can be tributed (by owner / by opponent)", [=] {
						YGO::Player owner = YGO::Duel::getPlayer(side);
						YGO::Player other = owner.opponent();
						YGO::Zone z = owner.zone((uint8_t)zoneIdx);
						std::cout << "By owner: " << (z.CanBeTributed(owner) ? "yes" : "no")
							<< ", by opponent: " << (z.CanBeTributed(other) ? "yes" : "no") << "\n";
						});
				}
				m.Add("Change card ID", [=] {
					long id;
					if (!AskCardId(id)) return;
					YGO::Duel::getPlayer(side).zone((uint8_t)zoneIdx).card().ChangeID((uint16_t)id);
					Done();
					});
				});
		}

		void AddPlayerFunctions(Menu& m, uint8_t side)
		{
			m.Add("Draw", [=] {
				long n;
				if (!AskInt("Cards to draw", 1, 60, n)) return;
				YGO::Duel::getPlayer(side).Draw((uint8_t)n);
				Done();
				});
			m.Add("Deal effect damage", [=] {
				long n;
				if (!AskInt("Damage", 1, 65535, n)) return;
				YGO::Duel::getPlayer(side).DealDamage((uint16_t)n);
				Done();
				});
			m.Add("Gain LP", [=] {
				long n;
				if (!AskInt("LP to gain", 1, 65535, n)) return;
				YGO::Duel::getPlayer(side).GainLP((uint16_t)n);
				Done();
				});
			m.Add("Pay LP", [=] {
				long n;
				if (!AskInt("LP to pay", 1, 65535, n)) return;
				YGO::Duel::getPlayer(side).PayLP((uint16_t)n);
				Done();
				});
			m.Add("Mill", [=] {
				long n;
				if (!AskInt("Cards to mill", 1, 80, n)) return;
				bool banish = AskFlag("Banish instead of sending to the graveyard?", false);
				YGO::Duel::getPlayer(side).Mill((uint8_t)n, banish);
				Done();
				});
			m.Add("Discard a hand card by index", [=] {
				YGO::Player p = YGO::Duel::getPlayer(side);
				if (p.cardsInHand() == 0)
				{
					std::cout << "The hand is empty.\n";
					return;
				}
				long idx;
				if (!AskInt("Hand index", 0, p.cardsInHand() - 1, idx)) return;
				bool byOpponent = AskFlag("Discarded by the opponent's effect?", false);
				p.Discard((uint8_t)idx, byOpponent);
				Done();
				});
			m.Add("Discard random hand cards", [=] {
				long n;
				if (!AskInt("Cards to discard", 1, 80, n)) return;
				bool byOpponent = AskFlag("Discarded by the opponent's effect?", false);
				YGO::Duel::getPlayer(side).DiscardRandom((uint8_t)n, byOpponent);
				Done();
				});
			m.Add("Force discard (player chooses)", [=] {
				long n;
				if (!AskInt("Cards to discard", 1, 80, n)) return;
				bool byOpponent = AskFlag("Discarded by the opponent's effect?", false);
				YGO::Duel::getPlayer(side).ForceDiscard((uint8_t)n, byOpponent);
				Done();
				});
			m.Add("Move a hand card to the deck", [=] {
				YGO::Player p = YGO::Duel::getPlayer(side);
				if (p.cardsInHand() == 0)
				{
					std::cout << "The hand is empty.\n";
					return;
				}
				long idx;
				if (!AskInt("Hand index", 0, p.cardsInHand() - 1, idx)) return;
				bool top = AskFlag("Put on top of the deck? (no = bottom)", true);
				p.MoveCardFromHandToDeck((uint8_t)idx, top);
				Done();
				});
			m.Add("Pick a random hand card (animation)", [=] {
				YGO::Player p = YGO::Duel::getPlayer(side);
				if (p.cardsInHand() == 0)
				{
					std::cout << "The hand is empty.\n";
					return;
				}
				YGO::Card picked = p.GetRandomCardInHand();
				std::cout << "Picked: " << SafeName(picked) << "\n";
				});
			m.Add("Reveal the top card of the deck", [=] {
				YGO::Player p = YGO::Duel::getPlayer(side);
				if (p.cardsInDeck() == 0)
				{
					std::cout << "The deck is empty.\n";
					return;
				}
				p.RevealTopCard();
				Done();
				});
			m.Add("Roll a dice", [=] {
				std::cout << "Rolled: " << int(YGO::Duel::getPlayer(side).RollDice()) << "\n";
				});
			m.Add("Roll a dice with a chosen result", [=] {
				long n;
				if (!AskInt("Result", 1, 6, n)) return;
				YGO::Duel::getPlayer(side).RollRiggedDice((uint8_t)n);
				Done();
				});
			m.Add("Shuffle the deck", [=] {
				YGO::Duel::getPlayer(side).ShuffleDeck();
				Done();
				});
			m.Add("Set the 'normal summoned this turn' flag", [=] {
				bool summoned = AskFlag("Normal summoned this turn?", true);
				YGO::Duel::getPlayer(side).SetNormalSummonedThisTurn(summoned);
				Done();
				});
			m.Add("Select a card in hand (in-game prompt)", [=] {
				bool started = YGO::Duel::getPlayer(side).SelectCardInHand();
				std::cout << (started ? "Selection started.\n" : "There was nothing to select.\n");
				});
			m.Add("Check: can summon / can set monsters", [=] {
				YGO::Player p = YGO::Duel::getPlayer(side);
				std::cout << "Can summon: " << (p.CanSummon() ? "yes" : "no")
					<< ", can set monsters: " << (p.CanSetMonsters() ? "yes" : "no") << "\n";
				});
			m.Add("Add a card to hand (by card ID)", [=] {
				YGO::Player p = YGO::Duel::getPlayer(side);
				if (p.cardsInDeck() == 0)
				{
					std::cout << "The deck is empty.\n";
					return;
				}
				long id;
				if (!AskCardId(id)) return;

				p.deck(0).ChangeID((uint16_t)id);
				p.Draw();
				Done();
				});
			m.Add("Special summon a card (by card ID)", [=] {
				YGO::Player p = YGO::Duel::getPlayer(side);
				if (p.cardsInDeck() == 0)
				{
					std::cout << "The deck is empty.\n";
					return;
				}
				long id;
				if (!AskCardId(id)) return;
				bool set = AskFlag("Set it face-down?", false);

				p.deck(0).ChangeID((uint16_t)id);
				p.deck(0).SpecialSummon(side, set);
				Done();
				});

			m.Header("Coins and declarations");
			m.Add("Toss a coin (call it)", [=] {
				bool heads = AskFlag("Call heads? (no = tails)", true);
				long zone;
				if (!AskInt("Zone to show it at (-1 = default)", -1, 10, zone)) return;
				bool won = YGO::Duel::getPlayer(side).Toss(heads ? Shared::Types::Coin::Heads : Shared::Types::Coin::Tails, (int)zone);
				std::cout << "Called " << (heads ? "heads" : "tails") << ": " << (won ? "right" : "wrong") << "\n";
				});
			m.Add("Toss three coins", [=] {
				long zone;
				if (!AskInt("Zone to show it at (-1 = default)", -1, 10, zone)) return;
				auto coins = YGO::Duel::getPlayer(side).TripleToss((int)zone);
				int heads = 0;
				std::cout << "Results:";
				for (auto coin : coins)
				{
					bool isHeads = coin == Shared::Types::Coin::Heads;
					heads += isHeads;
					std::cout << " " << (isHeads ? "heads" : "tails");
				}
				std::cout << "  (" << heads << " heads)\n";
				});
			m.Add("Declare a card name (opens a window)", [=] {
				uint16_t id = YGO::Duel::getPlayer(side).DeclareCard();
				if (id == 0xFFFF)
				{
					std::cout << "Cancelled or no card with that name.\n";
					return;
				}
				const char* name = YGO::Card::name(id);
				std::cout << "Declared: " << (name ? name : "?") << " (" << id << ", " << Hex(id) << ")\n";
				});
		}

		void PlayerMenu(uint8_t side)
		{
			Run("Player " + std::to_string(side), [=](Menu& m) {
				YGO::Player player = YGO::Duel::getPlayer(side);

				m.Info(PlayerLabel(side));
				m.Info("Hand " + std::to_string(player.cardsInHand()) + " | Deck " + std::to_string(player.cardsInDeck()) +
					" | Grave " + std::to_string(player.cardsInGrave()) + " | Extra " + std::to_string(player.cardsInExtra()) +
					" | Banished " + std::to_string(player.cardsInBanish()));
				m.Info("Normal summoned this turn: " + YesNo(player.NormalSummonedThisTurn()) + "  Free Monster Zone: " + YesNo(player.HasFreeMonsterZone()));

				m.Header("Field");
				for (int z = 0; z < 11; z++)
				{
					m.Add(ZoneLabel(side, z), [=] {
						if (YGO::Duel::getPlayer(side).zone((uint8_t)z).isEmpty())
						{
							std::cout << "That zone is empty.\n";
							return;
						}
						ZoneMenu(side, z);
						});
				}

				m.Header("Containers");
				for (Container c : kContainers)
				{
					m.Add(std::string(ContainerName(c)) + " (" + std::to_string(CountOf(player, c)) + ")", [=] {
						ContainerMenu(side, c);
						});
				}
				m.Add("All cards (by name)", [=] {
					AllCardsMenu(side);
					});

				m.Header("Functions");
				AddPlayerFunctions(m, side);
				});
		}

		void AddDuelFunctions(Menu& m)
		{
			m.Add("Show a dialog", [] {
				static std::string text;
				if (!AskText("Dialog text", text)) return;
				long mode;
				if (!AskInt("Mode (0 OK, 1 Yes/No, 2-3 Options, 4 Type, 5 Attribute, 6 Position, 7 Coin)", 0, 7, mode)) return;
				YGO::Duel::ShowDialog(text.c_str(), (DialogMode)mode);
				Done();
				});
			m.Add("Show the last dialog result", [] {
				auto result = YGO::Duel::DialogResult();
				std::cout << "Raw: " << int(result.Answer)
					<< "  Answer: " << (result.Answer == Shared::Types::Answer::Yes ? "Yes" : "No")
					<< "  Type: " << TypeName(result.Type)
					<< "  Attribute: " << AttributeName(result.Attribute)
					<< "  Position: " << (result.Position == Position::Attack ? "Attack" : "Defense")
					<< "  Coin: " << (result.Coin == Shared::Types::Coin::Heads ? "Heads" : "Tails")
					<< "  Option: " << result.OptionIndex << "\n";
				});
			m.Add("Clear tribute marks", [] {
				YGO::Duel::ClearTributeMarks();
				Done();
				});
			m.Add("Clear fusion marks", [] {
				YGO::Duel::ClearFusionMarks();
				Done();
				});
			m.Add("Send the marked zones", [] {
				long dest;
				if (!AskInt("Destination (0 Graveyard, 1 Banished)", 0, 1, dest)) return;
				bool destroy = AskFlag("Count as destroyed?", true);
				YGO::Duel::SendMarkedZones(dest == 0 ? Location::GRAVE : Location::BANISHED, destroy);
				Done();
				});
			m.Add("Clear the once-per-turn flags", [] {
				YGO::Duel::ClearHardOncePerTurnFlags();
				Done();
				});
			m.Add("Check: face-up copies of a card on the field", [] {
				long id;
				if (!AskCardId(id)) return;
				std::cout << "Face-up copies: " << YGO::Duel::IsCardFaceUpOnTheField((uint16_t)id) << "\n";
				});
			m.Add("Check: card effect used this turn (hard once per turn)", [] {
				long player, id;
				if (!AskInt("Player", 0, 1, player)) return;
				if (!AskCardId(id)) return;
				std::cout << (YGO::Duel::UsedCardEffectThisTurn((uint8_t)player, (uint16_t)id) ? "Used.\n" : "Not used.\n");
				});
		}
	}

	// ------------------------------------------------------------------- API

	void Run(const std::string& title, const std::function<void(Menu&)>& build, const std::string& exitLabel)
	{
		for (;;)
		{
			Menu menu(title);
			build(menu);
			menu.Print(exitLabel);

			std::cout << "> ";
			std::string line;
			if (!ReadLine(line)) return;

			long choice;
			if (!ParseInt(line, choice) || choice < 0 || choice > static_cast<long>(menu.ItemCount()))
			{
				std::cout << "Invalid choice.\n";
				continue;
			}
			system("cls");
			if (choice == 0) return;

			menu.Invoke(static_cast<size_t>(choice - 1));
			if (g_goBack)
			{
				g_goBack = false;
				return;
			}
		}
	}

	void OpenMainMenu()
	{
		// Enable ANSI color codes in the console
		HANDLE out = GetStdHandle(STD_OUTPUT_HANDLE);
		DWORD consoleMode = 0;
		if (GetConsoleMode(out, &consoleMode)) SetConsoleMode(out, consoleMode | ENABLE_VIRTUAL_TERMINAL_PROCESSING);

		Run("Duel", [](Menu& m) {
			m.Info(std::string("Phase: ") + PhaseName(YGO::Duel::currentPhase()) +
				"  |  Turn player: " + std::to_string(YGO::Duel::turnPlayer().playerIndex));
			YGO::Zone last = YGO::Duel::LastMonsterSummoned();
			if (last.getIndex() < 5)
				m.Info("Last monster summoned: Player " + std::to_string(last.getSide()) + ", " + ZoneLabel(last.getSide(), last.getIndex()));

			m.Header("Players");
			for (uint8_t side = 0; side < 2; side++)
			{
				m.Add(PlayerLabel(side), [side] { PlayerMenu(side); });
			}

			m.Header("Duel functions");
			AddDuelFunctions(m);
			}, "Quit");
	}
}