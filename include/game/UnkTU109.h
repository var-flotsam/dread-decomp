#pragma once

// UnkTU109: functions of this translation unit that other files call (tools/tu_map.py unit 109,
// 0x71001239b0-0x71001259f4). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/UnkSegment2D.h"
#include "types.h"

struct UnkPolygonCollection2D;
struct UnkPool_0x48;
struct UnkStruct_0x48;
struct UnkTileOutlineList;
void fn_7100123eb4(UnkTileOutlineList* self);
UnkStruct_0x48* ResolveHandleToPoolSlot(UnkPool_0x48* pool, u32 handle);
void fn_7100123f1c(void* self, const void* other);
void fn_7100123f58(void* self, void* other);
void fn_7100123fb0(UnkTileOutlineList* self);
UnkSegment2D fn_710012436c(const UnkPolygonCollection2D* self, u32 handle);
void fn_71001243d4(UnkPolygonCollection2D* self);
