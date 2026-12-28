#pragma once

// CElectricReactionComponent: functions of this translation unit that other files call (tools/tu_map.py unit 1233,
// 0x71007cf880-0x71007d02dc). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkElectricLight_ovb0130;
struct UnkSmartObjectActor;
struct UnkSmartObjectUserA;
UnkSmartObjectUserA* fn_71007cfd8c(UnkSmartObjectActor* actor);
UnkElectricLight_ovb0130* fn_71007cfcb0(void* target);
