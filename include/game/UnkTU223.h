#pragma once

// UnkTU223: functions of this translation unit that other files call (tools/tu_map.py unit 223,
// 0x710019bd2c-0x710019c69c). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

namespace base::math { struct Matrix44; }
struct UnkBlendLayer_710019c284;
void fn_710019c564(void* target, f32 a, f32 b, f32 c, f32 d);
void fn_710019c284(UnkBlendLayer_710019c284* self);
void fn_710019bd2c(void*);
void fn_710019c474(void*, const base::math::Matrix44*);
