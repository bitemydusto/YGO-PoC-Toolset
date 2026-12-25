#include "GOAT.h"

namespace
{
	uint16_t  SPIRIT_REAPER = 0xffff;

	bool Effect_SpiritReaper(int& state, EffectContext* self, EffectContext* target)
	{
		if (self->responseWindow() == ResponseWindow::BATTLE_DAMAGE)
		{
			self->sourcePlayer().opponent().DiscardRandom(1, true);
			return true;
		}
		if (self->inOriginalLocation() && self->sourceZone().faceUp()) self->sourceZone().Destroy();
		return true;
	}
	bool Condition_SpiritReaper(EffectContext* self, EffectContext* target)
	{
		return self->responseWindow() != ResponseWindow::BATTLE_DAMAGE || Duel::BattleResult().isDirectAttack();
	}

	void ReaperTargeted(EffectContext* ctx, uint8_t respondingSide)
	{
		if (ctx->sourcePlayer().playerIndex == respondingSide) return;

		for (int i = 0; i < ctx->targetZones().size(); i++)
		{
			auto zone = ctx->targetZones()[i];
			if (zone.card().id() == SPIRIT_REAPER && zone.faceUp())
			{
				zone.card().InvokeEffect();
			}
		}
	}
}
void Install_SpiritReaper()
{
	CardBuilder builder("Spirit Reaper", SPIRIT_REAPER);
	builder
		.BattleProtection()
		.DamageInflictedTrigger()
		.Effect({
			.effect = Effect_SpiritReaper,
			.condition = Condition_SpiritReaper,
			});

	if (!builder.Build()) return;

	Event::OnEffectActivated(ReaperTargeted);
}