#pragma once

// UnkTU307: functions of this translation unit that other files call (tools/tu_map.py unit 307,
// 0x7100215dac-0x710021685c). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

namespace base::math { struct Vector3; }
struct UnkPoolBox;
struct UnkBounded;
void ExtendBoundingBoxToContainPoint(UnkBounded* self, const void* point);  // Grows the bounds to hold a point.
void fn_7100215e1c(UnkPoolBox* self);
// The box's base constructor.
void fn_7100215dcc(UnkPoolBox* self, const base::math::Vector3* min, const base::math::Vector3* max);
// The box's centre.
base::math::Vector3 fn_7100215ef4(UnkPoolBox* self);
