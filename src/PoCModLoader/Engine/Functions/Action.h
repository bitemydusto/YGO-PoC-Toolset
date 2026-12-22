#pragma once

#include <cstdint>
#include "../../Engine/Structures/EffectBlock.h"
#include "../../Shared/Types/Location.h"

namespace Engine::Functions::Action
{
	// Pays the specified amount of LP to the player
	void PayLP(uint32_t playerIdx, uint32_t amount);
	// Sends the card from the field to the destination based on the zone bit field (16 bit for each field, first 11 bits -> monster/st/fieldspell)
	// destCode: 0xb = hand, 0xd = deck, 0xe = grave, 0xf = banish
	// fxCode: bit field for effect, 0 = no effect, 2 = play destroy sound and visual effect
	uint32_t SendCardFromField(Engine::Structures::EffectBlock* block, uint32_t zoneBitField, Shared::Types::Location destCode, uint32_t fxCode);
	// Discards the card at the specified hand index for the specified player
	uint32_t DiscardFromHand(uint32_t playerIdx, uint32_t handIdx, uint32_t byEffect);
	// Deals the specified amount of effect damage to the player
	void DealEffectDamage(uint32_t playerIdx, uint32_t amount);
	// Banishes the specified card from the graveyard for the specified player
	void BanishFromGrave(uint32_t playerIdx, uint32_t* card, uint32_t flag);
	// Summons a monster using the pre-set summon parameters
	void Summon();
	// Normal summons/sets a monster from the hand of the specified player to the specified zone, consuming the packed tributes if given
	void NormalSummon(uint32_t playerIdx, uint32_t handIdx, uint32_t destZone, uint32_t packedTributes, int set);
	// Marks the specified zone for tribute with a visual effect
	void MarkZoneForTribute(uint32_t side, uint32_t zone);
	// Tributes the monster in the specified zone
	void TributeZone(uint32_t side, uint32_t zone);
	// Pays the cost of chain energy for the specified player
	void PayChainEnergy(uint32_t playerIdx);
	void Draw(uint8_t playerIdx, uint8_t count);
	void AddEffectEntityToZone(uint32_t sideZonePack, uint32_t effectIntID, uint16_t effectPack);
	void ShowDialog(const char* text);
	void ShowDialog2(uint32_t value);
	void ShowDialogOptions(uint32_t option1, uint32_t option2);
	uint32_t SetTargetParams(uint32_t block, int param2, uint32_t* target);
	void InitiateSelectionList(uint32_t playerIdx, uint32_t type, uint32_t cardID, uint32_t location);
	void PopulateSelectionList(uint32_t playerIdx, uint32_t cardID, uint32_t param3);
	void SetSelectedItemIndex(uint32_t index);
	void StoreTarget(void* block, uint16_t value);
	void QueueCommand(uint16_t opCode, uint32_t arg0, uint32_t arg1, uint32_t flag);
	void AddTargetedCardToHand(uint8_t* block, uint32_t playerIdx, uint32_t* param3);
	void QueueEffect(uint32_t pack, uint32_t instance, uint32_t extra);
	void ChainEffect(uint32_t pack, uint32_t instance, uint32_t* source, uint32_t extra);
	void SelectCardsToDiscard(uint32_t playerIdx, uint32_t amount, int monsterOnly, int byEffect);
	void ChangeMonsterPosition(uint8_t* block, uint32_t playerIdx, uint32_t zoneIdx, uint32_t set, uint32_t param5);
	uint32_t ToggleMonsterPosition(uint32_t playerIdx, uint32_t zoneIdx, uint32_t toggleSet, uint32_t param4, uint32_t param5);
	void ToggleFaceUp(uint32_t playerIdx, uint32_t zoneIdx, int allowFlipTrigger, uint32_t effectIntID);
	void FlashCardPortrait(uint32_t side, uint32_t cardIntID, uint32_t zone);
	void MillCards(uint32_t playerIdx, uint32_t amount, int fxFlag);
	void DiscardRandomCard(uint32_t playerIdx, uint32_t byEffect, uint32_t amount);
	int GetRandomNumber(int max);
	void GainLP(uint32_t playerIdx, uint32_t amount);
	void SelectCardInOppHand(uint32_t activatingPlayerIdx);
	void MarkCardForFusion(uint32_t playerIdx, Shared::Types::Location location, uint32_t selectedColumn);
	void PutCardFromHandToDeck(uint32_t playerIdx, uint32_t handIdx, uint32_t top);
	void SetupSelector(uint8_t selectionType, uint16_t cardID);
	void InitiateSelector();
	void IssueCommand(uint32_t command, uint32_t source, uint32_t destination, uint32_t param3);
	uint32_t SummonStateMachine(int position, int summonType, int consumeNormal);
	bool MoveCardOnTheField(uint8_t* block, int srcSide, char srcZone, int destSide, int destZone);
	// equipment, target = packed location (zone << 8 | side)
	// mode = 1 : regular equip, 5 : absorbed monster
	void EquipCard(int targetIdx, uint16_t equipment, uint16_t target, int mode);
	void ClearTributeMarks();
	void ClearFusionMark(uint8_t side, uint8_t loc, uint8_t col);
	void RemoveEffectEntity(uint32_t side, uint32_t zone, int effectIdx);
	void TargetZone(uint32_t* param, uint32_t side, uint32_t zone);
	void SpecialSummonFromHand(uint32_t playerIdx, uint32_t handIdx, uint32_t destZone, uint32_t packedTributes, uint32_t position);
	void SpecialSummonWithPositionSelection(uint32_t side, uint32_t* card, uint32_t positionSelectorType, uint32_t flags, uint32_t sourceLocation, uint32_t owner);
	void SpecialSummonWithSpecifiedPosition(uint32_t side, uint32_t* card, uint32_t faceUp, uint32_t position, uint32_t flags, uint32_t sourceLocation, uint32_t owner);
	uint32_t DestroyEffect(uint32_t* param, uint32_t* param2, int param3);
	uint32_t TargetFieldCard(uint32_t* param, int param2, int param3);
	void InitiateInteraction(uint8_t playerIdx, uint8_t mode, uint16_t arg0, uint16_t arg1);
	void SetPlayerStateFlag(uint32_t playerIdx, uint32_t flagIdx, uint32_t value);
	void SetZoneStateFlag(uint32_t side, uint32_t zone, uint32_t flagIdx, uint32_t value);
	void ShuffleHand(uint32_t playerIdx);
}
