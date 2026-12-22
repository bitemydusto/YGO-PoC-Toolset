#pragma once

#include <cstdint>

namespace Engine::Addresses::Functions::Action
{
	inline constexpr uintptr_t PAY_LP = 0x005783b0;
	inline constexpr uintptr_t SEND_CARD_FROM_FIELD = 0x005768b0;
	inline constexpr uintptr_t DISCARD_FROM_HAND = 0x005758c0;
	inline constexpr uintptr_t DEAL_EFFECT_DAMAGE = 0x00578430;
	inline constexpr uintptr_t BANISH_FROM_GRAVE = 0x00575f30;
	inline constexpr uintptr_t SUMMON = 0x005ad890;
	inline constexpr uintptr_t NORMAL_SUMMON = 0x005ad710;
	inline constexpr uintptr_t MARK_ZONE_FOR_TRIBUTE = 0x00486bb0;
	inline constexpr uintptr_t TRIBUTE_ZONE = 0x00577a80;
	inline constexpr uintptr_t PAY_CHAIN_ENERGY = 0x0059cfe0;
	inline constexpr uintptr_t DRAW = 0x00578ab0;
	inline constexpr uintptr_t ADD_EFFECT_ENTITY_TO_ZONE = 0x0056ab60;
	inline constexpr uintptr_t SHOW_DIALOG = 0x005bf860;
	inline constexpr uintptr_t SHOW_DIALOG_OPTIONS = 0x005bfa00;
	inline constexpr uintptr_t SETUP_SELECTOR = 0x005bfa00;
	inline constexpr uintptr_t SET_TARGET_PARAMS = 0x005833e0;
	inline constexpr uintptr_t INITIATE_SELECTION_LIST = 0x0040c990;
	inline constexpr uintptr_t POPULATE_SELECTION_LIST = 0x00599d70;
	inline constexpr uintptr_t SET_SELECTED_ITEM_INDEX = 0x0040cd00;
	inline constexpr uintptr_t STORE_TARGET = 0x00592a40;
	inline constexpr uintptr_t QUEUE_COMMAND = 0x005b91e0;
	inline constexpr uintptr_t ADD_TARGETED_CARD_TO_HAND = 0x00575ca0;
	inline constexpr uintptr_t QUEUE_EFFECT = 0x005ba500;
	inline constexpr uintptr_t CHAIN_EFFECT = 0x005ba720;
	inline constexpr uintptr_t SELECT_CARDS_TO_DISCARD = 0x005bce30;
	inline constexpr uintptr_t CHANGE_MONSTER_POSITION = 0x00575130;
	inline constexpr uintptr_t TOGGLE_MONSTER_POSITION = 0x00575160;
	inline constexpr uintptr_t TOGGLE_FACE_UP = 0x00574ec0;
	inline constexpr uintptr_t FLASH_CARD_PORTRAIT = 0x005782e0;
	inline constexpr uintptr_t MILL_CARDS = 0x00578b00;
	inline constexpr uintptr_t DISCARD_RANDOM_CARD = 0x005bcec0;
	inline constexpr uintptr_t GET_RANDOM_NUMBER = 0x005bde20;
	inline constexpr uintptr_t GAIN_LP = 0x00578740;
	inline constexpr uintptr_t SELECT_CARD_IN_OPP_HAND = 0x005bcf30;
	inline constexpr uintptr_t MARK_CARD_FOR_FUSION = 0x00486bf0;
	inline constexpr uintptr_t PUT_CARD_FROM_HAND_TO_DECK = 0x005757f0;
	inline constexpr uintptr_t INITIATE_SELECTOR = 0x005bfa20;
	inline constexpr uintptr_t SUMMON_STATE_MACHINE = 0x0059dee0;
	inline constexpr uintptr_t MOVE_CARD_ON_THE_FIELD = 0x00577bf0;
	inline constexpr uintptr_t EQUIP_CARD = 0x00574900;
	inline constexpr uintptr_t CLEAR_TRIBUTE_MARKS = 0x00486c30;
	inline constexpr uintptr_t CLEAR_FUSION_MARK = 0x00486c10;
	inline constexpr uintptr_t REMOVE_EFFECT_ENTITY = 0x005695e0;
	inline constexpr uintptr_t TARGET_ZONE = 0x00592a80;
	inline constexpr uintptr_t SPECIAL_SUMMON_FROM_HAND = 0x005adbc0;
	inline constexpr uintptr_t SPECIAL_SUMMON_WITH_POSITION_SELECTION = 0x005adae0;
	inline constexpr uintptr_t SPECIAL_SUMMON_WITH_SPECIFIED_POSITION = 0x005ad9f0;
	inline constexpr uintptr_t DESTROY_EFFECT = 0x00585C10;
	inline constexpr uintptr_t TARGET_FIELD_CARD = 0x00596570;
	inline constexpr uintptr_t INITIATE_INTERACTION = 0x005bcce0;
	inline constexpr uintptr_t SET_PLAYER_STATE_FLAG = 0x00579880;
	inline constexpr uintptr_t SET_ZONE_STATE_FLAG = 0x005798e0;
	inline constexpr uintptr_t SHUFFLE_HAND = 0x00579730;
}