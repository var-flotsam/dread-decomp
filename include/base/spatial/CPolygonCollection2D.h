#pragma once

// CPolygonCollection2D: functions of this translation unit that other files call (tools/tu_map.py unit 109,
// 0x71001239b0-0x71001259f4). One declaration per symbol: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkPolygonArray_l124f84;
struct UnkSegment2D;
struct UnkPool_0x48;
struct UnkStruct_0x48;
struct UnkPolygonCollection2D;
struct UnkPolygonProbe;
bool fn_71001244ac(UnkPolygonCollection2D* self, u32 handle, const UnkPolygonProbe* probe);
UnkStruct_0x48* fn_7100124344(UnkPool_0x48* pool, u32 handle);
// Whether one of the polygons has the segment as an edge, within the tolerance.
bool fn_7100124f84(const UnkPolygonArray_l124f84* polygons, const UnkSegment2D* segment, bool either_way,
                   f32 tolerance);
