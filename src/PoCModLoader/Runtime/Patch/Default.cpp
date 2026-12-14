#include "../Registry/Registry.h"
#include "../Registry/CardFlags.h"
#include "../../Engine/Addresses/Data/GameState.h"
#include "../../Engine/Functions/CardProperty.h"
#include "../../Engine/Structures/EffectScript.h"
#include "../../Shared/Cards.h"
#include <vector>
#include "../../SDK/YGO.h"
#include "Patch.h"

namespace Runtime::Patch
{
	void LoadDefaultData()
	{
		using Engine::Functions::CardProperty::GetCardIntId;
		using namespace Engine::Addresses::Data::GameState;

		// Stock effect scripts: 443 entries of 6 dwords, sorted by card ID
		auto stock = reinterpret_cast<const Engine::Structures::EffectScript*>(EFFECT_SCRIPT_LIST);
		auto scripts = Runtime::Registry::GetEffectScripts();
		for (size_t i = 0; i < 443; i++)
		{
			if (stock[i].cardID == 0) continue;
			scripts[GetCardIntId(stock[i].cardID) & 0xfff] = stock[i];
		}

		// Stock fusions: 52 two-material recipes, then 3 three-material recipes
		auto fusions = reinterpret_cast<const uint16_t*>(FUSION2_LIST);
		for (size_t i = 0; i < 52; i++, fusions += 3)
		{
			Runtime::Registry::RegisterFusion(fusions[0], { fusions[1], fusions[2] });
		}
		for (size_t i = 0; i < 3; i++, fusions += 4)
		{
			Runtime::Registry::RegisterFusion(fusions[0], { fusions[1], fusions[2], fusions[3] });
		}

		AddStockTags();
		PatchStockCards();
	}
	void AddStockTags()
	{
		// Destroy
		Registry::AddCardTag(Shared::Cards::TIME_WIZARD, Shared::Types::CardTag::DESTROY); // 0xf
		Registry::AddCardTag(Shared::Cards::REAPER_OF_THE_CARDS, Shared::Types::CardTag::DESTROY); // 0x53
		Registry::AddCardTag(Shared::Cards::MAN_EATER, Shared::Types::CardTag::DESTROY); // 0x9d
		Registry::AddCardTag(Shared::Cards::ANCIENT_JAR, Shared::Types::CardTag::DESTROY); // 0xa6
		Registry::AddCardTag(Shared::Cards::DARK_HOLE, Shared::Types::CardTag::DESTROY); // 0x14f
		Registry::AddCardTag(Shared::Cards::RAIGEKI, Shared::Types::CardTag::DESTROY); // 0x150
		Registry::AddCardTag(Shared::Cards::ZONE_EATER, Shared::Types::CardTag::DESTROY); // 0x188
		Registry::AddCardTag(Shared::Cards::STEEL_SCORPION, Shared::Types::CardTag::DESTROY); // 0x189
		Registry::AddCardTag(Shared::Cards::BLAST_JUGGLER, Shared::Types::CardTag::DESTROY); // 0x1a0
		Registry::AddCardTag(Shared::Cards::ARMED_NINJA, Shared::Types::CardTag::DESTROY); // 0x1d4
		Registry::AddCardTag(Shared::Cards::AIR_EATER, Shared::Types::CardTag::DESTROY); // 0x1d7
		Registry::AddCardTag(Shared::Cards::TRAP_MASTER, Shared::Types::CardTag::DESTROY); // 0x1df
		Registry::AddCardTag(Shared::Cards::DRAGON_SEEKER, Shared::Types::CardTag::DESTROY); // 0x1f3
		Registry::AddCardTag(Shared::Cards::MAN_EATER_BUG, Shared::Types::CardTag::DESTROY); // 0x1f4
		Registry::AddCardTag(Shared::Cards::ACID_TRAP_HOLE, Shared::Types::CardTag::DESTROY); // 0x2ac
		Registry::AddCardTag(Shared::Cards::WIDESPREAD_RUIN, Shared::Types::CardTag::DESTROY); // 0x2ad
		Registry::AddCardTag(Shared::Cards::JIGEN_BAKUDAN, Shared::Types::CardTag::DESTROY); // 0x2db
		Registry::AddCardTag(Shared::Cards::BLAST_SPHERE, Shared::Types::CardTag::DESTROY); // 0x2df
		Registry::AddCardTag(Shared::Cards::BARREL_DRAGON, Shared::Types::CardTag::DESTROY); // 0x2e6
		Registry::AddCardTag(Shared::Cards::RING_OF_DESTRUCTION, Shared::Types::CardTag::DESTROY); // 0x3ab
		Registry::AddCardTag(Shared::Cards::CHAIN_DESTRUCTION, Shared::Types::CardTag::DESTROY); // 0x3c9
		Registry::AddCardTag(Shared::Cards::FISSURE, Shared::Types::CardTag::DESTROY); // 0x3e9
		Registry::AddCardTag(Shared::Cards::TRAP_HOLE, Shared::Types::CardTag::DESTROY); // 0x3ea
		Registry::AddCardTag(Shared::Cards::REMOVE_TRAP, Shared::Types::CardTag::DESTROY); // 0x3ec
		Registry::AddCardTag(Shared::Cards::DE_SPELL, Shared::Types::CardTag::DESTROY); // 0x3f1
		Registry::AddCardTag(Shared::Cards::ANTI_RAIGEKI, Shared::Types::CardTag::DESTROY); // 0x3fe
		Registry::AddCardTag(Shared::Cards::TRIBUTE_TO_THE_DOOMED, Shared::Types::CardTag::DESTROY); // 0x3ff
		Registry::AddCardTag(Shared::Cards::SOLEMN_JUDGMENT, Shared::Types::CardTag::DESTROY); // 0x404
		Registry::AddCardTag(Shared::Cards::SEVEN_TOOLS_OF_THE_BANDIT, Shared::Types::CardTag::DESTROY); // 0x406
		Registry::AddCardTag(Shared::Cards::HORN_OF_HEAVEN, Shared::Types::CardTag::DESTROY); // 0x407
		Registry::AddCardTag(Shared::Cards::EXILE_OF_THE_WICKED, Shared::Types::CardTag::DESTROY); // 0x40d
		Registry::AddCardTag(Shared::Cards::MIRROR_FORCE, Shared::Types::CardTag::DESTROY); // 0x420
		Registry::AddCardTag(Shared::Cards::HEAVY_STORM, Shared::Types::CardTag::DESTROY); // 0x425
		Registry::AddCardTag(Shared::Cards::GRYPHON_WING, Shared::Types::CardTag::DESTROY); // 0x426
		Registry::AddCardTag(Shared::Cards::FINAL_DESTINY, Shared::Types::CardTag::DESTROY); // 0x42b
		Registry::AddCardTag(Shared::Cards::SNATCH_STEAL, Shared::Types::CardTag::DESTROY); // 0x42c
		Registry::AddCardTag(Shared::Cards::MYSTICAL_SPACE_TYPHOON, Shared::Types::CardTag::DESTROY); // 0x437
		Registry::AddCardTag(Shared::Cards::CALL_OF_THE_HAUNTED, Shared::Types::CardTag::DESTROY); // 0x447
		Registry::AddCardTag(Shared::Cards::DUST_TORNADO, Shared::Types::CardTag::DESTROY); // 0x446
		Registry::AddCardTag(Shared::Cards::CYBER_JAR, Shared::Types::CardTag::DESTROY); // 0x452
		Registry::AddCardTag(Shared::Cards::KOTODAMA, Shared::Types::CardTag::DESTROY); // 0x464
		Registry::AddCardTag(Shared::Cards::NOBLEMAN_OF_CROSSOUT, Shared::Types::CardTag::DESTROY); // 0x485
		Registry::AddCardTag(Shared::Cards::PREMATURE_BURIAL, Shared::Types::CardTag::DESTROY); // 0x488
		Registry::AddCardTag(Shared::Cards::NOBLEMAN_OF_EXTERMINATION, Shared::Types::CardTag::DESTROY); // 0x486
		Registry::AddCardTag(Shared::Cards::THOUSAND_KNIVES, Shared::Types::CardTag::DESTROY); // 0x4bb
		Registry::AddCardTag(Shared::Cards::MYSTIC_BOX, Shared::Types::CardTag::DESTROY); // 0x4bd
		Registry::AddCardTag(Shared::Cards::MAKIU, Shared::Types::CardTag::DESTROY); // 0x4e0
		Registry::AddCardTag(Shared::Cards::MICHIZURE, Shared::Types::CardTag::DESTROY); // 0x515
		Registry::AddCardTag(Shared::Cards::INFINITE_DISMISSAL, Shared::Types::CardTag::DESTROY); // 0x52a
		Registry::AddCardTag(Shared::Cards::BOMBARDMENT_BEETLE, Shared::Types::CardTag::DESTROY); // 0x539
		Registry::AddCardTag(Shared::Cards::_4_STARRED_LADYBUG_OF_DOOM, Shared::Types::CardTag::DESTROY); // 0x53a
		Registry::AddCardTag(Shared::Cards::TORRENTIAL_TRIBUTE, Shared::Types::CardTag::DESTROY); // 0x591
		Registry::AddCardTag(Shared::Cards::OFFERINGS_TO_THE_DOOMED, Shared::Types::CardTag::DESTROY); // 0x5ab
		Registry::AddCardTag(Shared::Cards::JOWGEN_THE_SPIRITUALIST, Shared::Types::CardTag::DESTROY); // 0x5e6
		Registry::AddCardTag(Shared::Cards::THE_LAST_WARRIOR_FROM_ANOTHER_PLANET, Shared::Types::CardTag::DESTROY); // 0x5f6
		Registry::AddCardTag(Shared::Cards::SKULL_LAIR, Shared::Types::CardTag::DESTROY); // 0x5fc
		Registry::AddCardTag(Shared::Cards::DESTRUCTION_PUNCH, Shared::Types::CardTag::DESTROY); // 0x5ff
		Registry::AddCardTag(Shared::Cards::BLIND_DESTRUCTION, Shared::Types::CardTag::DESTROY); // 0x600
		Registry::AddCardTag(Shared::Cards::EKIBYO_DRAKMORD, Shared::Types::CardTag::DESTROY); // 0x60c}

		// Search
		Registry::AddCardTag(Shared::Cards::SANGAN, Shared::Types::CardTag::SEARCH);
		Registry::AddCardTag(Shared::Cards::WITCH_OF_THE_BLACK_FOREST, Shared::Types::CardTag::SEARCH);
		Registry::AddCardTag(Shared::Cards::SENJU_OF_THE_THOUSAND_HANDS, Shared::Types::CardTag::SEARCH);
		Registry::AddCardTag(Shared::Cards::SONIC_BIRD, Shared::Types::CardTag::SEARCH);
		Registry::AddCardTag(Shared::Cards::THUNDER_DRAGON, Shared::Types::CardTag::SEARCH);
		Registry::AddCardTag(Shared::Cards::FUSION_SAGE, Shared::Types::CardTag::SEARCH);
		Registry::AddCardTag(Shared::Cards::PAINFUL_CHOICE, Shared::Types::CardTag::SEARCH);
		Registry::AddCardTag(Shared::Cards::DARK_SAGE, Shared::Types::CardTag::SEARCH);

		// Draw
		Registry::AddCardTag(Shared::Cards::SKELENGEL, Shared::Types::CardTag::DRAW);
		Registry::AddCardTag(Shared::Cards::MORPHING_JAR, Shared::Types::CardTag::DRAW);
		Registry::AddCardTag(Shared::Cards::GRACEFUL_CHARITY, Shared::Types::CardTag::DRAW);
		Registry::AddCardTag(Shared::Cards::POT_OF_GREED, Shared::Types::CardTag::DRAW);
		Registry::AddCardTag(Shared::Cards::UPSTART_GOBLIN, Shared::Types::CardTag::DRAW);
		Registry::AddCardTag(Shared::Cards::CARD_DESTRUCTION, Shared::Types::CardTag::DRAW);
		Registry::AddCardTag(Shared::Cards::JAR_OF_GREED, Shared::Types::CardTag::DRAW);

		// Summon from deck
		Registry::AddCardTag(Shared::Cards::MAGICAL_HATS, Shared::Types::CardTag::SUMMON_DECK);
		Registry::AddCardTag(Shared::Cards::LAST_WILL, Shared::Types::CardTag::SUMMON_DECK);
		Registry::AddCardTag(Shared::Cards::CYBER_JAR, Shared::Types::CardTag::SUMMON_DECK);
		Registry::AddCardTag(Shared::Cards::GIANT_RAT, Shared::Types::CardTag::SUMMON_DECK);
		Registry::AddCardTag(Shared::Cards::UFO_TURTLE, Shared::Types::CardTag::SUMMON_DECK);
		Registry::AddCardTag(Shared::Cards::GIANT_GERM, Shared::Types::CardTag::SUMMON_DECK);
		Registry::AddCardTag(Shared::Cards::NIMBLE_MOMONGA, Shared::Types::CardTag::SUMMON_DECK);
		Registry::AddCardTag(Shared::Cards::SHINING_ANGEL, Shared::Types::CardTag::SUMMON_DECK);
		Registry::AddCardTag(Shared::Cards::MOTHER_GRIZZLY, Shared::Types::CardTag::SUMMON_DECK);
		Registry::AddCardTag(Shared::Cards::FLYING_KAMAKIRI_No1, Shared::Types::CardTag::SUMMON_DECK);
		Registry::AddCardTag(Shared::Cards::MYSTIC_TOMATO, Shared::Types::CardTag::SUMMON_DECK);
		Registry::AddCardTag(Shared::Cards::DARK_MAGIC_CURTAIN, Shared::Types::CardTag::SUMMON_DECK);
		Registry::AddCardTag(Shared::Cards::INSECT_IMITATION, Shared::Types::CardTag::SUMMON_DECK);
		Registry::AddCardTag(Shared::Cards::BUBONIC_VERMIN, Shared::Types::CardTag::SUMMON_DECK);
		Registry::AddCardTag(Shared::Cards::DRILL_BUG, Shared::Types::CardTag::SUMMON_DECK);

		// Send from deck
		Registry::AddCardTag(Shared::Cards::NEEDLE_WORM, Shared::Types::CardTag::SEND_FROM_DECK);
		Registry::AddCardTag(Shared::Cards::PAINFUL_CHOICE, Shared::Types::CardTag::SEND_FROM_DECK);
		Registry::AddCardTag(Shared::Cards::GRAVEKEEPERS_SERVANT, Shared::Types::CardTag::SEND_FROM_DECK);
		Registry::AddCardTag(Shared::Cards::CYBER_JAR, Shared::Types::CardTag::SEND_FROM_DECK);
		Registry::AddCardTag(Shared::Cards::MORPHING_JAR_No2, Shared::Types::CardTag::SEND_FROM_DECK);
	}
	namespace
	{
		using namespace YGO;
		using namespace Shared;
		using namespace Shared::Types;

		bool Effect_Stein(int& state, EffectContext* self, EffectContext* target)
		{
			switch (state)
			{
				case 0:
				{
					Duel::ShowDialog("Select a @3Fusion Monster@0 to @2Summon@0");
					state++;
				}break;
				case 1:
				{
					self->sourcePlayer().OpenSelectionMenu(1, Location::EXTRA, [self](std::vector<Card>& list)
						{
							for (int i = 0; i < self->sourcePlayer().cardsInExtra(); i++)
							{
								auto card = self->sourcePlayer().extra(i);
								if (!card.IsSynchro() && card.CanBeSummonedByEffect())
								{
									list.push_back(card);
								}
							}
						});
					state++;
				}break;
				case 2:
				{
					if (Duel::SelectedCards().empty()) return false;
					Duel::SelectedCards()[0].SpecialSummon(self->sourcePlayer().playerIndex, Position::Attack);
					return true;
				}
			}
			return false;
		}
		bool Condition_Stein(int& state, EffectContext* self, EffectContext* target)
		{
			return self->sourcePlayer().LP() > 5000 &&
				self->sourcePlayer().CanSummon() &&
				self->sourcePlayer().HasFreeMonsterZone() &&
				self->sourcePlayer().NumberOfCardsInLocation(Location::EXTRA, [](Card card)
					{
						return !card.IsSynchro() && card.CanBeSummonedByEffect();
					}) > 0;
		}
		bool Cost_Stein(int& state, EffectContext* self, EffectContext* target)
		{
			self->sourcePlayer().PayLP(5000);
			return true;
		}

		int summonZone = -1;
		bool IsValidFusion(Card card)
		{
			return !card.IsSynchro() && card.CanBeSummonedByEffect();
		}
		bool HasValidFusion(Player player)
		{
			for (size_t i = 0; i < player.cardsInExtra(); i++)
			{
				if (IsValidFusion(player.extra(i))) return true;
			}
			return false;
		}
		bool IsValidTribute(Zone zone, EffectContext* self)
		{
			if (zone.isEmpty() || !zone.MonsterZone()) return false;

			auto source = self->sourceZone();
			if (zone.getSide() == source.getSide() && zone.getIndex() == source.getIndex()) return false;

			return zone.CanBeTributed(self->sourcePlayer());
		}

		bool Effect_SOI(int& state, EffectContext* self, EffectContext* target)
		{
			auto player = self->sourcePlayer();

			switch (state)
			{
				case 0:
				{
					if (!player.CanSummon() || !player.HasFreeMonsterZone() || !HasValidFusion(player)) return true;

					Duel::ShowDialog("Select a @3Fusion Monster@0 to Special Summon.");
					state++;
				}break;
				case 1:
				{
					player.OpenSelectionMenu(1, Location::EXTRA, [self](std::vector<Card>& list)
						{
							for (size_t i = 0; i < self->sourcePlayer().cardsInExtra(); i++)
							{
								auto card = self->sourcePlayer().extra(i);
								if (IsValidFusion(card)) list.push_back(card);
							}
						});
					state++;
				}break;
				case 2:
				{
					auto selectedCards = Duel::SelectedCards();
					if (selectedCards.empty()) return false;

					summonZone = player.GetFreeMonsterZoneIndex();
					selectedCards[0].SpecialSummon(player.playerIndex);
					state++;
				}break;
				case 3:
				{
					if (summonZone >= 0 && !player.zone(summonZone).isEmpty())
					{
						ZoneEffect effect = ZoneEffect::TemporaryEffect(Shared::Cards::SUMMONER_OF_ILLUSIONS, 1);
						player.zone(summonZone).AddEffect(effect);
					}
					summonZone = -1;

					return true;
				}
			}

			return false;
		}
		bool Condition_SOI(int& state, EffectContext* self, EffectContext* target)
		{
			auto player = self->sourcePlayer();

			if (!player.CanSummon()) return false;
			if (!HasValidFusion(player)) return false;
			if (Duel::IsCardFaceUpOnTheField(Cards::MASK_OF_RESTRICT)) return false;

			return Duel::NumberOfCardsOnField([self](Zone zone) { return IsValidTribute(zone, self); }) > 0;
		}
		bool Cost_SOI(int& state, EffectContext* self, EffectContext* target)
		{
			switch (state)
			{
				case 0:
				{
					Duel::ShowDialog("Select @31@0 other monster to Tribute.");
					state++;
				}break;
				case 1:
				{
					if (!Duel::FieldSelectionConfirmed()) return false;
					auto zone = Duel::SelectedZone();

					if (!IsValidTribute(zone, self)) return false;

					zone.MarkForTribute();
					zone.Tribute();

					return true;
				}
			}

			return false;
		}
		void EndPhase()
		{
			for (uint8_t side = 0; side < 2; side++)
			{
				auto player = Duel::getPlayer(side);
				for (uint8_t i = 0; i < 5; i++)
				{
					auto zone = player.zone(i);
					if (zone.isEmpty()) continue;

					for (int j = 0; j < zone.effectCount(); j++)
					{
						auto effect = zone.effect(j);
						if (effect.type == ZoneEffectType::Temporary)
						{
							if (effect.sourceID == Shared::Cards::SUMMONER_OF_ILLUSIONS)
							{
								zone.Destroy();
								break;
							}
						}
					}
				}
			}
		}

	}
	void PatchStockCards()
	{
		CardBuilder stein;
		stein
			.ID(Shared::Cards::CYBER_STEIN)
			.Activatable()
			.Effect({
				.effect = Effect_Stein,
				.condition = Condition_Stein,
				.cost = Cost_Stein
				})
			.Build();

		Event::OnPhase(Phase::EndPhase, EndPhase);

		CardBuilder builder;
		builder
			.ID(Shared::Cards::SUMMONER_OF_ILLUSIONS)
			.Flip()
			.Effect({
				.effect = Effect_SOI,
				.condition = Condition_SOI,
				.cost = Cost_SOI
				})
			.Build();
	}
}