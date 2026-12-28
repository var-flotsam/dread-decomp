#pragma once

// UnkTU1160: functions of this translation unit that other files call (tools/tu_map.py unit 1160,
// 0x71007457cc-0x7100745a7c). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkTransition;
struct UnkTransitionTarget;
struct UnkMember_e8_b42;
void fn_7100745804(UnkMember_e8_b42*);
void fn_710074580c(void* sub);  // Resets an object's sub-object.
void fn_71007457cc(void* self);
void fn_7100745994(UnkTransition* self, UnkTransitionTarget* target, u32 frames, u32 mode, f32 value);
