#pragma once

// UnkTU244: functions of this translation unit that other files call (tools/tu_map.py unit 244,
// 0x71001b76ec-0x71001bb60c). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkXformNode.h"
#include "types.h"

struct UnkLookAtView;
struct UnkXformTarget;
struct UnkCullView;
void fn_71001b76ec(UnkCullView* self);
void fn_71001b7a60(UnkCullView* self);
void fn_71001ba980(UnkXformTarget* target, const base::math::Vector3* pos);
void fn_71001ba864(UnkXformTarget* target, const base::math::Vector3* pos);
void fn_71001b7eb4(UnkLookAtView* self);  // recomputes the view from the aim
void fn_71001bab1c(void* sub, f32 scale);
void fn_71001ba374(UnkXformTarget* target, f32 value);
