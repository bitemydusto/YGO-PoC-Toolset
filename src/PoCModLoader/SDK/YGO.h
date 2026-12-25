#pragma once

#include "Game/Card.h"
#include "Game/Duel.h"
#include "Game/Player.h"
#include "Game/Zone.h"
#include "Game/ZoneEffect.h"
#include "Game/BattleResult.h"

#include "CardBuilder/CardBuilder.h"
#include "Effect/EffectCallbacks.h"
#include "Effect/Common.h"
#include "Event/Events.h"
#include "Rule/Rule.h"

#include "../Shared/Cards.h"
#include "../Shared/Logger/Logger.h"
#include "../Shared/Types/Types.h"

#include "Version.h"

#ifndef MODLOADER_EXPORTS
__declspec(selectany) uint32_t YGO_SdkVersion = YGO_SDK_VERSION;
#pragma comment(linker, "/EXPORT:YGO_SdkVersion=?YGO_SdkVersion@@3IA,DATA")
#endif

using namespace YGO;
using namespace Shared;
using namespace Shared::Types;