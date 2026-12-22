#include "Action.h"
#include "../Addresses/Functions/Action.h"

namespace Engine::Functions::Action
{
	void PayLP(uint32_t playerIdx, uint32_t amount)
	{
		reinterpret_cast<void(__cdecl*)(uint32_t, uint32_t)>(Addresses::Functions::Action::PAY_LP)(playerIdx, amount);
	}
	uint32_t SendCardFromField(Engine::Structures::EffectBlock* block, uint32_t zoneBitField, Shared::Types::Location destCode, uint32_t fxCode)
	{
		return reinterpret_cast<uint32_t(__cdecl*)(Engine::Structures::EffectBlock*, uint32_t, Shared::Types::Location, uint32_t)>(Addresses::Functions::Action::SEND_CARD_FROM_FIELD)(block, zoneBitField, destCode, fxCode);
	}
	uint32_t DiscardFromHand(uint32_t playerIdx, uint32_t handIdx, uint32_t flag)
	{
		return reinterpret_cast<uint32_t(__cdecl*)(uint32_t, uint32_t, uint32_t)>(Addresses::Functions::Action::DISCARD_FROM_HAND)(playerIdx, handIdx, flag);
	}
	void DealEffectDamage(uint32_t playerIdx, uint32_t amount)
	{
		reinterpret_cast<void(__cdecl*)(uint32_t, uint32_t)>(Addresses::Functions::Action::DEAL_EFFECT_DAMAGE)(playerIdx, amount);
	}
	void BanishFromGrave(uint32_t playerIdx, uint32_t* card, uint32_t flag)
	{
		reinterpret_cast<void(__cdecl*)(uint32_t, uint32_t*, uint32_t)>(Addresses::Functions::Action::BANISH_FROM_GRAVE)(playerIdx, card, flag);
	}
	void Summon()
	{
		reinterpret_cast<void(__cdecl*)()>(Addresses::Functions::Action::SUMMON)();
	}
	void NormalSummon(uint32_t playerIdx, uint32_t handIdx, uint32_t destZone, uint32_t packedTributes, int set)
	{
		reinterpret_cast<void(__cdecl*)(uint32_t, uint32_t, uint32_t, uint32_t, int)>(Addresses::Functions::Action::NORMAL_SUMMON)(playerIdx, handIdx, destZone, packedTributes, set);
	}
	void MarkZoneForTribute(uint32_t side, uint32_t zone)
	{
		reinterpret_cast<void(__cdecl*)(uint32_t, uint32_t)>(Addresses::Functions::Action::MARK_ZONE_FOR_TRIBUTE)(side, zone);
	}
	void TributeZone(uint32_t side, uint32_t zone)
	{
		reinterpret_cast<void(__cdecl*)(uint32_t, uint32_t)>(Addresses::Functions::Action::TRIBUTE_ZONE)(side, zone);
	}
	void PayChainEnergy(uint32_t playerIdx)
	{
		reinterpret_cast<void(__cdecl*)(uint32_t)>(Addresses::Functions::Action::PAY_CHAIN_ENERGY)(playerIdx);
	}
	void Draw(uint8_t playerIdx, uint8_t count)
	{
		reinterpret_cast<void(__cdecl*)(uint8_t, uint8_t)>(Addresses::Functions::Action::DRAW)(playerIdx, count);
	}
	// sideZonePack = (zone << 8) | side
	// effectPack = (param << 8) | (duration << 4) | (type & 0xf)
	void AddEffectEntityToZone(uint32_t sideZonePack, uint32_t effectIntID, uint16_t effectPack)
	{
		reinterpret_cast<void(__cdecl*)(uint32_t, uint32_t, uint16_t)>(Addresses::Functions::Action::ADD_EFFECT_ENTITY_TO_ZONE)(sideZonePack, effectIntID, effectPack);
	}
	void ShowDialog(const char* text)
	{
		reinterpret_cast<void(__cdecl*)(const char*)>(Addresses::Functions::Action::SHOW_DIALOG)(text);
	}
	void ShowDialog2(uint32_t value)
	{
		reinterpret_cast<void(__cdecl*)(uint32_t)>(Addresses::Functions::Action::SHOW_DIALOG)(value);
	}
	void ShowDialogOptions(uint32_t option1, uint32_t option2)
	{
		reinterpret_cast<void(__cdecl*)(uint32_t, uint32_t)>(Addresses::Functions::Action::SHOW_DIALOG_OPTIONS)(option1, option2);
	}
	uint32_t SetTargetParams(uint32_t block, int param2, uint32_t* target)
	{
		return reinterpret_cast<uint32_t(__cdecl*)(uint32_t, int, uint32_t*)>(Addresses::Functions::Action::SET_TARGET_PARAMS)(block, param2, target);
	}
	void InitiateSelectionList(uint32_t playerIdx, uint32_t type, uint32_t cardID, uint32_t location)
	{
		reinterpret_cast<void(__cdecl*)(uint32_t, uint32_t, uint32_t, uint32_t)>(Addresses::Functions::Action::INITIATE_SELECTION_LIST)(playerIdx, type, cardID, location);
	}
	void PopulateSelectionList(uint32_t playerIdx, uint32_t cardID, uint32_t param3)
	{
		reinterpret_cast<void(__cdecl*)(uint32_t, uint32_t, uint32_t)>(Addresses::Functions::Action::POPULATE_SELECTION_LIST)(playerIdx, cardID, param3);
	}
	void SetSelectedItemIndex(uint32_t index)
	{
		reinterpret_cast<void(__cdecl*)(uint32_t)>(Addresses::Functions::Action::SET_SELECTED_ITEM_INDEX)(index);
	}
	void StoreTarget(void* block, uint16_t value)
	{
		reinterpret_cast<void(__cdecl*)(void*, uint16_t)>(Addresses::Functions::Action::STORE_TARGET)(block, value);
	}
	void QueueCommand(uint16_t opCode, uint32_t arg0, uint32_t arg1, uint32_t flag)
	{
		reinterpret_cast<void(__cdecl*)(uint16_t, uint32_t, uint32_t, uint32_t)>(Addresses::Functions::Action::QUEUE_COMMAND)(opCode, arg0, arg1, flag);
	}
	void AddTargetedCardToHand(uint8_t* block, uint32_t playerIdx, uint32_t* param3)
	{
		reinterpret_cast<void(__cdecl*)(uint8_t*, uint32_t, uint32_t*)>(Addresses::Functions::Action::ADD_TARGETED_CARD_TO_HAND)(block, playerIdx, param3);
	}
	void QueueEffect(uint32_t pack, uint32_t instance, uint32_t extra)
	{
		reinterpret_cast<void(__cdecl*)(uint32_t, uint32_t, uint32_t)>(Addresses::Functions::Action::QUEUE_EFFECT)(pack, instance, extra);
	}
	void ChainEffect(uint32_t pack, uint32_t instance, uint32_t* source, uint32_t extra)
	{
		reinterpret_cast<void(__cdecl*)(uint32_t, uint32_t, uint32_t*, uint32_t)>(Addresses::Functions::Action::CHAIN_EFFECT)(pack, instance, source, extra);
	}
	void SelectCardsToDiscard(uint32_t playerIdx, uint32_t amount, int param3, int param4)
	{
		reinterpret_cast<void(__cdecl*)(uint32_t, uint32_t, int, int)>(Addresses::Functions::Action::SELECT_CARDS_TO_DISCARD)(playerIdx, amount, param3, param4);
	}
	void ChangeMonsterPosition(uint8_t* block, uint32_t playerIdx, uint32_t zoneIdx, uint32_t set, uint32_t param5)
	{
		reinterpret_cast<void(__cdecl*)(uint8_t*, uint32_t, uint32_t, uint32_t, uint32_t)>(Addresses::Functions::Action::CHANGE_MONSTER_POSITION)(block, playerIdx, zoneIdx, set, param5);
	}
	uint32_t ToggleMonsterPosition(uint32_t playerIdx, uint32_t zoneIdx, uint32_t toggleSet, uint32_t param4, uint32_t param5)
	{
		return reinterpret_cast<uint32_t(__cdecl*)(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t)>(Addresses::Functions::Action::TOGGLE_MONSTER_POSITION)(playerIdx, zoneIdx, toggleSet, param4, param5);
	}
	void ToggleFaceUp(uint32_t playerIdx, uint32_t zoneIdx, int allowFlipTrigger, uint32_t effectIntID)
	{
		reinterpret_cast<void(__cdecl*)(uint32_t, uint32_t, int, uint32_t)>(Addresses::Functions::Action::TOGGLE_FACE_UP)(playerIdx, zoneIdx, allowFlipTrigger, effectIntID);
	}
	void FlashCardPortrait(uint32_t side, uint32_t cardIntID, uint32_t zone)
	{
		reinterpret_cast<void(__cdecl*)(uint32_t, uint32_t, uint32_t)>(Addresses::Functions::Action::FLASH_CARD_PORTRAIT)(side, cardIntID, zone);
	}
	void MillCards(uint32_t playerIdx, uint32_t amount, int fxFlag)
	{
		reinterpret_cast<void(__cdecl*)(uint32_t, uint32_t, int)>(Addresses::Functions::Action::MILL_CARDS)(playerIdx, amount, fxFlag);
	}
	void DiscardRandomCard(uint32_t playerIdx, uint32_t param2, uint32_t amount)
	{
		reinterpret_cast<void(__cdecl*)(uint32_t, uint32_t, uint32_t)>(Addresses::Functions::Action::DISCARD_RANDOM_CARD)(playerIdx, param2, amount);
	}
	int GetRandomNumber(int max)
	{
		return reinterpret_cast<int(__cdecl*)(int)>(Addresses::Functions::Action::GET_RANDOM_NUMBER)(max);
	}
	void GainLP(uint32_t playerIdx, uint32_t amount)
	{
		reinterpret_cast<void(__cdecl*)(uint32_t, uint32_t)>(Addresses::Functions::Action::GAIN_LP)(playerIdx, amount);
	}
	void SelectCardInOppHand(uint32_t activatingPlayerIdx)
	{
		reinterpret_cast<void(__cdecl*)(uint32_t)>(Addresses::Functions::Action::SELECT_CARD_IN_OPP_HAND)(activatingPlayerIdx);
	}
	void MarkCardForFusion(uint32_t playerIdx, Shared::Types::Location location, uint32_t selectedColumn)
	{
		reinterpret_cast<void(__cdecl*)(uint32_t, Shared::Types::Location, uint32_t)>(Addresses::Functions::Action::MARK_CARD_FOR_FUSION)(playerIdx, location, selectedColumn);
	}
	void PutCardFromHandToDeck(uint32_t playerIdx, uint32_t handIdx, uint32_t top)
	{
		reinterpret_cast<void(__cdecl*)(uint32_t, uint32_t, uint32_t)>(Addresses::Functions::Action::PUT_CARD_FROM_HAND_TO_DECK)(playerIdx, handIdx, top);
	}
	void SetupSelector(uint8_t selectionType, uint16_t cardID)
	{
		reinterpret_cast<void(__cdecl*)(uint8_t, uint16_t)>(Addresses::Functions::Action::SETUP_SELECTOR)(selectionType, cardID);
	}
	void InitiateSelector()
	{
		reinterpret_cast<void(__cdecl*)()>(Addresses::Functions::Action::INITIATE_SELECTOR)();
	}
	void IssueCommand(uint32_t command, uint32_t source, uint32_t destination, uint32_t param3)
	{
		reinterpret_cast<void(__cdecl*)(uint32_t, uint32_t, uint32_t, uint32_t)>(Addresses::Functions::Action::QUEUE_COMMAND)(command, source, destination, param3);
	}
	uint32_t SummonStateMachine(int position, int summonType, int consumeNormal)
	{
		return reinterpret_cast<uint32_t(__cdecl*)(int, int, int)>(Addresses::Functions::Action::SUMMON_STATE_MACHINE)(position, summonType, consumeNormal);
	}
	bool MoveCardOnTheField(uint8_t* block, int srcSide, char srcZone, int destSide, int destZone)
	{
		return reinterpret_cast<bool(__cdecl*)(uint8_t*, int, char, int, int)>(Addresses::Functions::Action::MOVE_CARD_ON_THE_FIELD)(block, srcSide, srcZone, destSide, destZone);
	}
	void EquipCard(int targetIdx, uint16_t equipment, uint16_t target, int mode)
	{
		reinterpret_cast<void(__cdecl*)(int, uint16_t, uint16_t, int)>(Addresses::Functions::Action::EQUIP_CARD)(targetIdx, equipment, target, mode);
	}
	void ClearTributeMarks()
	{
		reinterpret_cast<void(__cdecl*)()>(Addresses::Functions::Action::CLEAR_TRIBUTE_MARKS)();
	}
	void ClearFusionMark(uint8_t side, uint8_t loc, uint8_t col)
	{
		reinterpret_cast<void(__cdecl*)(uint8_t, uint8_t, uint8_t)>(Addresses::Functions::Action::CLEAR_FUSION_MARK)(side, loc, col);
	}
	void RemoveEffectEntity(uint32_t side, uint32_t zone, int effectIdx)
	{
		reinterpret_cast<void(__cdecl*)(uint32_t, uint32_t, int)>(Addresses::Functions::Action::REMOVE_EFFECT_ENTITY)(side, zone, effectIdx);
	}
	void TargetZone(uint32_t* param, uint32_t side, uint32_t zone)
	{
		reinterpret_cast<void(__cdecl*)(uint32_t*, uint32_t, uint32_t)>(Addresses::Functions::Action::TARGET_ZONE)(param, side, zone);
	}
	void SpecialSummonFromHand(uint32_t playerIdx, uint32_t handIdx, uint32_t destZone, uint32_t packedTributes, uint32_t position)
	{
		reinterpret_cast<void(__cdecl*)(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t)>(Addresses::Functions::Action::SPECIAL_SUMMON_FROM_HAND)(playerIdx, handIdx, destZone, packedTributes, position);
	}
	void SpecialSummonWithPositionSelection(uint32_t side, uint32_t* card, uint32_t positionSelectorType, uint32_t flags, uint32_t sourceLocation, uint32_t owner)
	{
		reinterpret_cast<void(__cdecl*)(uint32_t, uint32_t*, uint32_t, uint32_t, uint32_t, uint32_t)>(Addresses::Functions::Action::SPECIAL_SUMMON_WITH_POSITION_SELECTION)(side, card, positionSelectorType, flags, sourceLocation, owner);
	}
	void SpecialSummonWithSpecifiedPosition(uint32_t side, uint32_t* card, uint32_t faceUp, uint32_t position, uint32_t flags, uint32_t sourceLocation, uint32_t owner)
	{
		reinterpret_cast<void(__cdecl*)(uint32_t, uint32_t*, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t)>(Addresses::Functions::Action::SPECIAL_SUMMON_WITH_SPECIFIED_POSITION)(side, card, faceUp, position, flags, sourceLocation, owner);
	}
	uint32_t DestroyEffect(uint32_t* param, uint32_t* param2, int param3)
	{
		return reinterpret_cast<uint32_t(__cdecl*)(uint32_t*, uint32_t*, int)>(Addresses::Functions::Action::DESTROY_EFFECT)(param, param2, param3);
	}
	uint32_t TargetFieldCard(uint32_t* param, int param2, int param3)
	{
		return reinterpret_cast<uint32_t(__cdecl*)(uint32_t*, int, int)>(Addresses::Functions::Action::TARGET_FIELD_CARD)(param, param2, param3);
	}
	void InitiateInteraction(uint8_t playerIdx, uint8_t mode, uint16_t arg0, uint16_t arg1)
	{
		reinterpret_cast<void(__cdecl*)(uint8_t, uint8_t, uint16_t, uint16_t)>(Addresses::Functions::Action::INITIATE_INTERACTION)(playerIdx, mode, arg0, arg1);
	}
	void SetPlayerStateFlag(uint32_t playerIdx, uint32_t flagIdx, uint32_t value)
	{
		reinterpret_cast<void(__cdecl*)(uint32_t, uint32_t, uint32_t)>(Addresses::Functions::Action::SET_PLAYER_STATE_FLAG)(playerIdx, flagIdx, value);
	}
	void SetZoneStateFlag(uint32_t side, uint32_t zone, uint32_t flagIdx, uint32_t value)
	{
		reinterpret_cast<void(__cdecl*)(uint32_t, uint32_t, uint32_t, uint32_t)>(Addresses::Functions::Action::SET_ZONE_STATE_FLAG)(side, zone, flagIdx, value);
	}
	void ShuffleHand(uint32_t playerIdx)
	{
		reinterpret_cast<void(__cdecl*)(uint32_t)>(Addresses::Functions::Action::SHUFFLE_HAND)(playerIdx);
	}
}