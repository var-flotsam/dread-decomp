#pragma once

// COBoxShape2D: functions of this translation unit that other files call (tools/tu_map.py unit 2516,
// 0x7100d6736c-0x7100d6936c). One declaration per function: include this instead of declaring one.
// Names and layouts are placeholders.
#include "types.h"

struct UnkRotatedShapeDesc_a48fe0;
struct UnkRotatedShape_a48fe0;

void fn_7100d682dc(void* shape);  // The OBOX2D shape's constructor.
void fn_7100d68324(UnkRotatedShape_a48fe0* self, const UnkRotatedShapeDesc_a48fe0* desc);
void fn_7100d6845c(UnkRotatedShape_a48fe0* self);
