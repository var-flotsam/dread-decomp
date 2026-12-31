#pragma once

// CPolygonCollectionShape: functions and globals of this translation unit that other files use (tools/tu_map.py unit 2515,
// 0x7100d625fc-0x7100d6736c). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "types.h"

struct UnkPolygonCollectionShape_b42a3;
struct UnkTileOutline;
struct UnkTileOutlines;
void fn_7100d62bd8(void* p);
void* fn_7100d62ca8(void* self, const void* other);  // Copy assignment of a sub-record (two callers' records hold one).
void fn_7100d62b04(UnkPolygonCollectionShape_b42a3* self);  // The POLYCOLLECTION2D shape's constructor.
void fn_7100d62d40(UnkTileOutlines* self, UnkTileOutline* outline);
void CPolygonCollectionShape_CopyConstruct(char*, const char*);
void fn_7100d633ec(UnkTileOutlines* self);
extern char g_unk_7101aa8b80[];  // The shape's vtable.
bool fn_7100d65fb0(void* area, const base::math::CVector2D* point);
void fn_7100d62e04(UnkTileOutlines* self, UnkTileOutline* outline);
