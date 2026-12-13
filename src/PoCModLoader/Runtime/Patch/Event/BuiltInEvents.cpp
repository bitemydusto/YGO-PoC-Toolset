#include "Event.h"
#include "../../Registry/Registry.h"
#include "../../../Engine/Structures/Duel.h"
#include "../../../Engine/Functions/Action.h"
#include "../../../Shared/Structures/EffectBlock.h"
#include "../../../Shared/Structures/FieldMaskGenerator.h"
#include "../../../Shared/Types/Types.h"
#include "../../../SDK/Game/Duel.h"

namespace Runtime::Patch::Event
{
	// Removes the once per turn flags and end-of-turn negation flags from the field and the hard once per turn flags
	void ResetSpecialFlags()
	{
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
							Engine::Functions::Action::RemoveEffectEntity(i, j, k);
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
		auto duel = Engine::Structures::Duel::getDuel();

		Shared::Structures::FieldMaskGenerator maskGen;
		for (size_t i = 0; i < 2; i++)
		{
			for (size_t j = 0; j < 5; j++)
			{
				uint16_t cardIntID = duel->players[i].cardZones[j].card.GetIntID();
				if (cardIntID != 0 && duel->players[i].cardZones[j].IsFaceUp())
				{
					if (Runtime::Registry::GetSpiritMonsters()[cardIntID])
					{
						maskGen.zones[i][j] = true;
						Engine::Functions::Action::FlashCardPortrait(j, cardIntID, 0);
					}
				}
			}
		}

		uint8_t block[32] = {};
		Engine::Functions::Action::SendCardFromField(reinterpret_cast<Shared::Structures::EffectBlock*>(block), maskGen.GenerateMask(), Shared::Types::Location::HAND, 0);
	}
}
