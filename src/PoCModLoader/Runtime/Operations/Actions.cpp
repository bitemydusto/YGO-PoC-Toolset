#include "Actions.h"

namespace Runtime::Operations::Actions
{
	void AddZoneEffect(uint8_t side, uint8_t zone, uint16_t cardId, uint16_t effectPack)
	{
		uint16_t cardIntId = Engine::Functions::CardProperty::GetCardIntId(cardId);
		Engine::Functions::Action::AddEffectEntityToZone((zone << 8) | side, cardIntId, effectPack);
	}
	void ChangeSelectionList(std::vector<uint32_t> dwordList, uint8_t flags)
	{
		*(uint8_t*)Engine::Addresses::Data::GameState::SELECTION_LIST_SIZE = dwordList.size();

		auto selectionList = (uint32_t*)Engine::Addresses::Data::GameState::SELECTION_LIST;
		auto selectionPickList = (uint16_t*)Engine::Addresses::Data::GameState::SELECTION_PICK_LIST;
		for (size_t i = 0; i < dwordList.size(); i++)
		{
			selectionList[i] = dwordList[i];
			selectionPickList[i] = flags;
		}
	}
}