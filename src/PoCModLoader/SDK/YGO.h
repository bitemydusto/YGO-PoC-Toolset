#pragma once

#include "Game/Card.h"
#include "Game/Duel.h"
#include "Game/Player.h"
#include "Game/Zone.h"
#include "Game/ZoneEffect.h"
#include "Game/BattleResult.h"

#include "CardBuilder/CardBuilder.h"
#include "Effects/EffectCallbacks.h"
#include "Event/Events.h"

#include "../Shared/Cards.h"
#include "../Shared/Logger/Logger.h"
#include "../Shared/Types/Types.h"

#include "Version.h"

#ifndef MODLOADER_EXPORTS
extern "C" __declspec(dllexport) inline const uint32_t YGO_SdkVersion = YGO_SDK_VERSION;
#endif