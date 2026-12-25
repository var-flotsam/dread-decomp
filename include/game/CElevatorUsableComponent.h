#pragma once

// CElevatorUsableComponent: functions of this translation unit that other files call (tools/tu_map.py unit 1591,
// 0x7100a80f20-0x7100a82b0c). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkSmartObjectActor;
struct UnkSmartObjectUserB;
UnkSmartObjectUserB* fn_7100a81ed0(UnkSmartObjectActor* actor);
