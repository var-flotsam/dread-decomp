#pragma once

// UnkTU2517: functions of this translation unit that other files call (tools/tu_map.py unit 2517,
// 0x7100d6936c-0x7100d6968c). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkSegment2D;
struct UnkSegmentShape;
void fn_7100d6936c(void* shape);  // The SEGMENT2D shape's constructor.
void fn_7100d69400(UnkSegmentShape* self);
void fn_7100d693ac(UnkSegmentShape* self, const UnkSegment2D* seg);
