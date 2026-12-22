#pragma once

// CPolygonCollection2D: functions of this translation unit that other files call (tools/tu_map.py unit 109,
// 0x71001239b0-0x71001259f4). One declaration per symbol: include this instead of declaring one.
// Names and layouts are placeholders.
#include "types.h"

struct UnkPolygonCollection2D;
struct UnkPolygonProbe;
bool fn_71001244ac(UnkPolygonCollection2D* self, u32 handle, const UnkPolygonProbe* probe);
