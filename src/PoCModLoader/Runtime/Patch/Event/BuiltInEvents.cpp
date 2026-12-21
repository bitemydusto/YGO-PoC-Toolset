#include "Event.h"
#include "../../Registry/Registry.h"
#include "../../../Engine/Structures/Duel.h"
#include "../../../Engine/Functions/Action.h"
#include "../../../Engine/Structures/EffectBlock.h"
#include "../../../Shared/Cards.h"
#include "../../../Shared/Types/Types.h"
#include "../../../SDK/Game/Duel.h"

namespace Runtime::Patch::Event
{
	// Removes the once per turn flags and end-of-turn negation flags from the field and the hard once per turn flags
	void ResetSpecialFlags()
	{
		if (!YGO::Duel::IsLocalAuthority()) return;
		auto duel = Engine::Structures::Duel::getDuel();
		for (size_t i = 0; i < 2; i++)
		{
			for (size_t j = 0; j < 11; j++)
			{
				if (duel->players[i].cardZones[j].card.GetIntID() != 0 && duel->players[i].cardZones[j].effectCount != 0)
				{
					for (size_t k = 0; k < duel->players[i].cardZones[j].effectCount;)
					{
						uint8_t type = duel->players[i].cardZones[j].zoneEffects[k].type & 0xf;
						uint8_t  subType = duel->players[i].cardZones[j].zoneEffects[k].type >> 4;
						if (type == 0xf && subType < 2)
						{
							auto zone = YGO::Duel::getPlayer(i).zone(j);
							auto effect = zone.effect(k);
							zone.RemoveEffect(effect);

						}
						else k++; // Only increment k if we didn't remove an effect, since removing shifts the array down
					}
				}
			}
		}
		YGO::Duel::ClearHardOncePerTurnFlags();
	}
	// Returns the face-up spirit monsters to the hand
	void ReturnSpiritsToHand()
	{
		if (!YGO::Duel::IsLocalAuthority()) return;
		for (size_t i = 0; i < 2; i++)
		{
			for (size_t j = 0; j < 5; j++)
			{
				auto zone = YGO::Duel::getPlayer(i).zone(j);
				if (Runtime::Registry::GetSpiritMonsters()[zone.card().intId()])
				{
					if (zone.faceUp() && zone.WasSummonedThisTurn())
					{
						Engine::Functions::Action::FlashCardPortrait(i, zone.card().intId(), j);
						zone.ToHand();
					}
				}
			}
		}
	}
	void OnSummon(YGO::Zone zone)
	{
		YGO::ZoneEffect summonedThisTurn = YGO::ZoneEffect::TemporaryEffect(Shared::Cards::EARTHBOUND_SPIRIT, 1);
		zone.AddEffect(summonedThisTurn);
	}
	void AfterDamageCalculation()
	{
		auto battleResult = YGO::Duel::BattleResult();
		auto attacker = battleResult.attacker().zone();
		auto defender = battleResult.defender().zone();
		if (defender.position() == Shared::Types::Position::Defense)
		{
			if (attacker.currentATK() > defender.currentDEF())
			{
				auto piercingCallback = Runtime::Registry::GetPiercingCallbacks(attacker.card().id());
				if (piercingCallback && piercingCallback(attacker))
				{
					uint16_t damage = attacker.currentATK() - defender.currentDEF();
					battleResult.defender().setDamage(damage);
				}
			}
		}
		for (size_t i = 0; i < 2; i++)
		{
			if (battleResult.side(i).isDestroyed())
			{
				auto protectionCallback = Runtime::Registry::GetBattleProtectionCallbacks(battleResult.side(i).zone().card().id());
				if (protectionCallback && protectionCallback(battleResult.side(i).zone()))
				{
					battleResult.side(i).setDestroyed(false);
				}
			}
		}
	}	
}
