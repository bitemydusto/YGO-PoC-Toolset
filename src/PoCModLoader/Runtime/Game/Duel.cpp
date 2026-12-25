#include "../../SDK/Game/Duel.h"
#include "../../Engine/Addresses/Data/GameState.h"
#include "../../Engine/Functions/Action.h"
#include "../../Engine/Functions/GameState.h"
#include "../../Engine/Functions/Selection.h"
#include "../../Engine/Addresses/Data/Input.h"
#include "../Operations/Actions.h"
#include "../Operations/FieldMaskGenerator.h"
#include "../../Engine/Structures/BattleResult.h"
#include "../../SDK/Effect/EffectContext.h"
#include "../../Engine/Structures/EffectBlock.h"
#include "../../Engine/Functions/CardProperty.h"

namespace YGO
{
	namespace
	{
		static std::vector<uint16_t> cardEffectsUsedThisTurn[2];
		static std::vector<Zone> markedZones;
	}
	Player Duel::turnPlayer()
	{
		auto turnInfo = Engine::Addresses::Data::GameState::TURN_INFO;
		return getPlayer(*(uint8_t*)turnInfo & 1);
	}
	Shared::Types::Phase Duel::currentPhase()
	{
		auto turnInfo = Engine::Addresses::Data::GameState::TURN_INFO;
		return (Shared::Types::Phase)(*(uint8_t*)turnInfo >> 1);
	}
	Player Duel::getPlayer(uint8_t index)
	{
		return Player(index);
	}
	Player Duel::getLocalPlayer()
	{
		uint8_t localSide = *(uint8_t*)Engine::Addresses::Data::GameState::SIDE_INFO & 1;
		return getPlayer(localSide);
	}
	bool Duel::IsLocalAuthority()
	{
		bool online = (*(uint8_t*)Engine::Addresses::Data::GameState::TURN_INFO & 0x10) != 0;
		if (!online) return true;
		return Duel::getLocalPlayer().playerIndex == 0;
	}
	bool Duel::IsOnline()
	{
		return (*(uint8_t*)Engine::Addresses::Data::GameState::TURN_INFO & 0x10) != 0;
	}
	void Duel::ShowDialog(const char* dlgText, Shared::Types::DialogMode mode, uint16_t cardID)
	{
		using namespace Engine::Functions;
		Action::ShowDialog(dlgText);
		if (mode != DialogMode::OK)
		{
			if (mode == DialogMode::YESNO)
			{
				Action::SetupSelector(1, 0);
			}
			else
			{
				Action::SetupSelector((uint8_t)mode, cardID);
				Action::InitiateSelector();
			}
		}
	}
	Shared::Structures::DialogResult Duel::DialogResult()
	{
		auto value = *(uint8_t*)Engine::Addresses::Data::Input::DLG_RESULT;

		Shared::Structures::DialogResult result;
		result.Answer = (Shared::Types::Answer)value;
		result.Attribute = (Shared::Types::Attribute)(value + 1);
		result.Type = (Shared::Types::CardType)(value + 1);
		result.Position = (Shared::Types::Position)value;
		result.Coin = (Shared::Types::Coin)value;
		result.OptionIndex = value;

		return result;
	}
	uint32_t Duel::IsCardFaceUpOnTheField(uint16_t cardID)
	{
		return Engine::Functions::GameState::IsCardFaceUpOnField(cardID);
	}
	bool Duel::UsedCardEffectThisTurn(uint8_t player, uint16_t cardID)
	{
		for (uint16_t id : cardEffectsUsedThisTurn[player])
		{
			if (id == cardID) return true;
		}
		return false;
	}
	void Duel::SetHardOncePerTurnFlag(uint8_t player, uint16_t cardID)
	{
		if (!UsedCardEffectThisTurn(player, cardID)) cardEffectsUsedThisTurn[player].push_back(cardID);
	}
	void Duel::ClearHardOncePerTurnFlags()
	{
		cardEffectsUsedThisTurn[0].clear();
		cardEffectsUsedThisTurn[1].clear();
	}
	void Duel::ClearTributeMarks()
	{
		Engine::Functions::Action::ClearTributeMarks();
	}
	void Duel::ClearFusionMarks()
	{
		for (uint8_t i = 0; i < 2; i++)
		{
			for (uint8_t j = 0; j < 0x10; j++)
			{
				uint8_t loc = j < 5 ? 0 : (j < 10 ? 5 : j);
				uint8_t col = j >= 10 ? 0 : j % 5;

				Engine::Functions::Action::ClearFusionMark(i, loc, col);
			}
		}
	}
	std::vector<Card> Duel::SelectedCards()
	{
		std::vector<Card> selectedCards;

		if (*(uint8_t*)Engine::Addresses::Data::GameState::SELECTION_LIST_SIZE == 0) return selectedCards;
		auto selectedDWORDs = Runtime::Operations::Actions::GetSelectedItems();


		for (size_t i = 0; i < 2; i++)
		{
			if (selectedCards.size() >= selectedDWORDs.size()) break;
			auto player = Duel::getPlayer(i);

			for (size_t j = 0; j < 11; j++)
			{
				for (size_t k = 0; k < selectedDWORDs.size(); k++)
				{
					if (selectedCards.size() >= selectedDWORDs.size()) break;
					if (*player.zone(j).card().dword() == selectedDWORDs[k])
					{
						selectedCards.push_back(player.zone(j).card());
					}
				}
			}
			for (size_t j = 0; j < player.cardsInHand(); j++)
			{
				for (size_t k = 0; k < selectedDWORDs.size(); k++)
				{
					if (selectedCards.size() >= selectedDWORDs.size()) break;
					if (*player.hand(j).dword() == selectedDWORDs[k])
					{
						selectedCards.push_back(player.hand(j));
					}
				}
			}
			for (size_t j = 0; j < player.cardsInGrave(); j++)
			{
				for (size_t k = 0; k < selectedDWORDs.size(); k++)
				{
					if (selectedCards.size() >= selectedDWORDs.size()) break;
					if (*player.grave(j).dword() == selectedDWORDs[k])
					{
						selectedCards.push_back(player.grave(j));
					}
				}
			}
			for (size_t j = 0; j < player.cardsInBanish(); j++)
			{
				for (size_t k = 0; k < selectedDWORDs.size(); k++)
				{
					if (selectedCards.size() >= selectedDWORDs.size()) break;
					if (*player.banish(j).dword() == selectedDWORDs[k])
					{
						selectedCards.push_back(player.banish(j));
					}
				}
			}
			for (size_t j = 0; j < player.cardsInExtra(); j++)
			{
				for (size_t k = 0; k < selectedDWORDs.size(); k++)
				{
					if (selectedCards.size() >= selectedDWORDs.size()) break;
					if (*player.extra(j).dword() == selectedDWORDs[k])
					{
						selectedCards.push_back(player.extra(j));
					}
				}
			}
			for (size_t j = 0; j < player.cardsInDeck(); j++)
			{
				for (size_t k = 0; k < selectedDWORDs.size(); k++)
				{
					if (selectedCards.size() >= selectedDWORDs.size()) break;
					if (*player.deck(j).dword() == selectedDWORDs[k])
					{
						selectedCards.push_back(player.deck(j));
					}
				}
			}
		}

		return selectedCards;
	}
	uint16_t Duel::DeclaredCard()
	{
		uint16_t cardIntID = *(uint16_t*)Engine::Addresses::Data::Input::DLG_RESULT & 0xfff;

		return Engine::Functions::CardProperty::GetCardId(cardIntID);
	}
	bool Duel::FieldSelectionConfirmed()
	{
		uint8_t loc = *(uint8_t*)Engine::Addresses::Data::Input::SELECTED_LOCATION;

		if (loc > 10) return false;
		return Engine::Functions::Selection::SelectionConfirmed();
	}
	bool Duel::HandSelectionConfirmed()
	{
		uint8_t loc = *(uint8_t*)Engine::Addresses::Data::Input::SELECTED_LOCATION;

		if (loc != 0xb) return false;
		return Engine::Functions::Selection::SelectionConfirmed();
	}
	Shared::Types::CursorPrompt Duel::CursorPrompt()
	{
		uint8_t prompt = (*(uint8_t*)Engine::Addresses::Data::Input::INPUT_INFO >> 3) & 0xf;
		
		return (Shared::Types::CursorPrompt)prompt;
	}
	Zone Duel::SelectedZone()
	{
		uint8_t side = *(uint8_t*)Engine::Addresses::Data::Input::SELECTED_SIDE;
		uint8_t loc = *(uint8_t*)Engine::Addresses::Data::Input::SELECTED_LOCATION;
		uint8_t col = *(uint8_t*)Engine::Addresses::Data::Input::SELECTED_COLUMN;

		return Duel::getPlayer(side).zone(loc + col);
	}
	Zone Duel::LastMonsterSummoned()
	{
		uint32_t summonParam = *(uint32_t*)Engine::Addresses::Data::GameState::SUMMON_PARAM;
		uint8_t side = summonParam & 1;
		uint8_t zone = (summonParam >> 1) & 0xf;
		
		return Duel::getPlayer(side).zone(zone);
	}
	Card Duel::SelectedHandCard()
	{
		uint8_t side = *(uint8_t*)Engine::Addresses::Data::Input::SELECTED_SIDE;
		uint8_t col = *(uint8_t*)Engine::Addresses::Data::Input::SELECTED_COLUMN;

		return Duel::getPlayer(side).hand(col);
	}
	uint8_t Duel::NumberOfCardsOnField(std::function<bool(Zone zone)> filter)
	{
		uint8_t n = 0;
		for (uint8_t i = 0; i < 2; i++)
		{
			n += getPlayer(i).NumberOfCardsOnField(filter);
		}
		return n;
	}
	uint8_t Duel::NumberOfCardsInLocation(Location location, std::function<bool(Card card)> filter)
	{
		uint8_t n = 0;
		for (uint8_t i = 0; i < 2; i++)
		{
			n += getPlayer(i).NumberOfCardsInLocation(location, filter);
		}
		return n;
	}
	void Duel::AddMarkedZone(Zone zone)
	{
		markedZones.push_back(zone);
	}
	void Duel::SendMarkedZones(Location destination, bool destroy)
	{
		if (markedZones.empty()) return;

		Runtime::Operations::FieldMaskGenerator maskGen;
		for (Zone zone : markedZones)
		{
			maskGen.zones[zone.getSide()][zone.getIndex()] = true;
		}

		auto block = Duel::currentEffectBlock;
		Engine::Functions::Action::SendCardFromField((Engine::Structures::EffectBlock*)block, maskGen.GenerateMask(), destination, destroy ? 2 : 0);

		markedZones.clear();
	}
	BattleResult Duel::BattleResult()
	{
		auto raw = Engine::Structures::BattleResult::getBattleResult();
		
		YGO::BattleResult result(raw);
		return result;
	}
	uint8_t Duel::ChainStackCount()
	{
		return *(uint8_t*)Engine::Addresses::Data::GameState::CHAIN_STACK_COUNT;
	}
	EffectContext Duel::ChainStack(uint8_t chainLink)
	{
		auto chainStack = (Engine::Structures::EffectBlock*)Engine::Addresses::Data::GameState::CHAIN_STACK;

		return EffectContext((uint8_t*)&chainStack[chainLink - 1]);
	}
	uint8_t Duel::EffectQueueCount()
	{
		return *(uint8_t*)Engine::Addresses::Data::GameState::EFFECT_QUEUE_COUNT;
	}
	EffectContext Duel::EffectQueue(uint8_t index)
	{
		auto effectQueue = (Engine::Structures::EffectBlock*)Engine::Addresses::Data::GameState::EFFECT_QUEUE;

		return EffectContext((uint8_t*)&effectQueue[index]);
	}

}