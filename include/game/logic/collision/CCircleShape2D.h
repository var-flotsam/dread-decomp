#pragma once

// CCircleShape2D: functions of this translation unit that other files call (tools/tu_map.py unit 2513,
// 0x7100d60c6c-0x7100d61d90). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkCircle2D;  // game/UnkCircle2D.h
struct UnkLavaDropsShape_A2_b71;
struct UnkSphereShape_ovb0135;
void fn_7100d61664(void* shape);  // The CIRCLE shape's constructor.
void fn_7100d618f8(UnkSphereShape_ovb0135* self, f32 radius);
void fn_7100d6169c(UnkLavaDropsShape_A2_b71* self, const void* source, f32 size);
void fn_7100d616fc(UnkLavaDropsShape_A2_b71* self, const UnkCircle2D* circle);  // The constructor from a circle.
void fn_7100d61750(UnkLavaDropsShape_A2_b71* self);
