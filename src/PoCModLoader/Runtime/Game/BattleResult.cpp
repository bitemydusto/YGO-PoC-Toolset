#include "../../SDK/Game/BattleResult.h"
#include "../../SDK/Game/Duel.h"
#include "../../Engine/Structures/BattleResult.h"

namespace YGO
{
	BattleResultSide::BattleResultSide(void* result, void* resultSide, uint8_t index)
	{
		this->result = result;
		this->resultSide = resultSide;
		this->index = index;
	}
	Zone BattleResultSide::zone()
	{
		auto battleResult = (Engine::Structures::BattleResult*)this->result;

		uint8_t idx = this->isAttacker() ? 0 : 1;
		return Duel::getPlayer(battleResult->GetSide(idx)).zone(battleResult->GetZone(idx));
	}
	bool BattleResultSide::isAttacker()
	{
		auto battleResult = (Engine::Structures::BattleResult*)this->result;
		return this->index == battleResult->GetSide(0);
	}
	bool BattleResultSide::isDestroyed()
	{
		auto battleResultSide = (Engine::Structures::BattleResultSide*)this->resultSide;
		return (battleResultSide->ResultFlags & 0x10) != 0;
	}
	void BattleResultSide::setDestroyed(bool destroyed)
	{
		auto battleResultSide = (Engine::Structures::BattleResultSide*)this->resultSide;
		if (destroyed) battleResultSide->ResultFlags |= 0x10;
		else battleResultSide->ResultFlags &= ~0x10;
	}
	uint16_t BattleResultSide::getDamage()
	{
		auto battleResult = (Engine::Structures::BattleResultSide*)this->resultSide;
		return battleResult->DamageTaken;
	}
	void BattleResultSide::setDamage(uint16_t damage)
	{
		auto battleResult = (Engine::Structures::BattleResultSide*)this->resultSide;
		battleResult->DamageTaken = damage;
	}


	BattleResult::BattleResult(void* result)
	{
		this->result = result;
	}
	BattleResultSide BattleResult::side(uint8_t index)
	{
		auto battleResult = (Engine::Structures::BattleResult*)this->result;
		return BattleResultSide(this->result, (void*)&battleResult->sides[index], index);
	}
	BattleResultSide BattleResult::attacker()
	{
		for (int i = 0; i < 2; i++)
		{
			BattleResultSide side = this->side(i);
			if (side.isAttacker()) return side;
		}
	}
	BattleResultSide BattleResult::defender()
	{
		for (int i = 0; i < 2; i++)
		{
			BattleResultSide side = this->side(i);
			if (!side.isAttacker()) return side;
		}
	}
	bool BattleResult::isDirectAttack()
	{
		auto battleResult = (Engine::Structures::BattleResult*)this->result;
		return (battleResult->StateFlags & 4) != 0;
	}
}