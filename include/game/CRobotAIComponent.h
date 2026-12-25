#pragma once

// CRobotAIComponent: functions of this translation unit that other files call (tools/tu_map.py unit 982,
// 0x7100661678-0x71006624a4). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkAutsharpAIBase_b47;
struct UnkRobotAIComponent;
void fn_7100661914(UnkAutsharpAIBase_b47* self);  // A thunk to the base AI component's destructor (fn_7100369380).
// The base step (fn_710110cca4 with `arg`), then, while the owner's life component is a CCharClassLifeComponent
// with an empty id for the owner, the character class's track and the owner's timeline id are set.
void fn_7100662110(UnkRobotAIComponent* self, void* arg);
