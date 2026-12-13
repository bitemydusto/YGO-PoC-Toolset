#include "Summon.h"
#include "../../../SDK/YGO.h"
#include "../Input/Input.h"
#include "../../Registry/SummonRegistry.h"
#include "../../../Engine/Structures/Duel.h"
#include "../../../Engine/Functions/Action.h"
#include "../../../Engine/Functions/Selection.h"
#include "../../../Engine/Addresses/Data/Misc.h"
#include "../../../Shared/Types/Types.h"
#include <vector>

namespace Runtime::Patch::Summon
{
	using namespace YGO;
	using namespace Shared::Types;
	namespace
	{
		int innerExtraState = 0;
		int innerSummonState = 0;

		SummonProcedure procedure = nullptr;
	}

	bool CustomSummon(uint8_t stateCode)
	{
		if (stateCode == 0xff)
		{
			switch (innerExtraState)
			{
				case 0:
				{
					Duel::turnPlayer().OpenSelectionMenu(1, Location::EXTRA, [](std::vector<Card>& list)
						{
							auto turnPlayer = Duel::turnPlayer();
							SummonCondition summonCondition;
							for (size_t i = 0; i < turnPlayer.cardsInExtra(); i++)
							{
								auto card = turnPlayer.extra(i);
								if (card.IsSynchro())
								{
									if (Registry::GetSummonConditions()[turnPlayer.extra(i).intId()].special)
									{
										summonCondition = Registry::GetSummonConditions()[turnPlayer.extra(i).intId()].special;

									}
									else
									{
										summonCondition = Runtime::Patch::Summon::GetSynchroCondition(turnPlayer.extra(i).intId(), turnPlayer.playerIndex);
									}
								}
								else summonCondition = Registry::GetSummonConditions()[turnPlayer.extra(i).intId()].special;

								if (summonCondition && summonCondition(turnPlayer.playerIndex))
								{
									list.push_back(turnPlayer.extra(i));
								}
							}
						});

					innerExtraState++;
				}break;
				case 1:
				{
					auto selectedCards = Duel::SelectedCards();
					if (selectedCards.size() == 0) return false;

					Card selectedCard = selectedCards[0];
					if (selectedCard.IsSynchro())
					{
						if (Registry::GetSummonProcedures()[selectedCard.intId()].special)
						{
							procedure = Registry::GetSummonProcedures()[selectedCard.intId()].special;
						}
						else
						{
							procedure = Runtime::Patch::Summon::GetSynchroProcedure(selectedCard.intId(), Duel::turnPlayer().playerIndex);
						}
					}
					else procedure = Registry::GetSummonProcedures()[selectedCard.intId()].special;

					innerExtraState++;
				}break;
				case 2:
				{
					bool finished = procedure(innerSummonState);

					if (finished)
					{
						*(uint32_t*)Engine::Addresses::Data::GameState::SUMMON_RUNNING_FLAGS &= 0xfffffffd;
						innerExtraState = 0;
						innerSummonState = 0;
						Input::extraRunning = 0;
						return true;
					}
				}
			}
		}
		else
		{
			auto idx = *(uint16_t*)Engine::Addresses::Data::GameState::LAST_CARD_USED & 0xfff;
			auto procedures = Registry::GetSummonProcedures()[idx];
			procedure = (stateCode == 0xfe) ? procedures.special : procedures.normal;

			bool finished = procedure(innerSummonState);

			if (finished)
			{
				innerSummonState = 0;

				return true;
			}
		}


		return false;
	}
}