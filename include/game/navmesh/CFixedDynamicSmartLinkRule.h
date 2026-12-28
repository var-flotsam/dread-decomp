#pragma once

// CFixedDynamicSmartLinkRule: functions of this translation unit that other files call (tools/tu_map.py unit 354,
// 0x710026d6d0-0x7100274548). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkSmartLinkEntryArray;
void fn_710026ead0(void* self);
void fn_7100272474(UnkSmartLinkEntryArray* self, u32 capacity);

namespace base::math {
struct CVector2D;
}
struct UnkNavMesh;
struct UnkRule_l26f790;
struct UnkShape_l26f790;
struct UnkSideId_l26f790;
template <class T>
struct UnkList_l26f790;
using UnkCells_l26f790 = UnkList_l26f790<u16>;
using UnkSides_l26f790 = UnkList_l26f790<UnkSideId_l26f790>;

// Follows the sides of the mesh from a side as one part of a rule's shape says, to the part's end.
bool fn_71002707c0(UnkRule_l26f790* self, UnkNavMesh* mesh, u32 flags, bool backwards, bool* forward, bool reverse,
                   u16 cell, u8 side, UnkShape_l26f790* shape, void* used, u32 cell_flags, u32 neighbour_flags,
                   UnkCells_l26f790* cells, UnkSides_l26f790* sides, UnkSides_l26f790* side_keys,
                   UnkSides_l26f790* cell_keys, bool* to_forward, u16& to_cell, u8& to_side,
                   base::math::CVector2D& to_point, u16* last_cell, u8* last_side, bool field_0x70, u16* from_cell,
                   u8* from_side, base::math::CVector2D* from_point, bool field_0x90);
// Follows the shape's parts from there, each from where the one before it ended.
bool fn_71002714a0(UnkRule_l26f790* self, UnkNavMesh* mesh, u32 flags, bool forward, bool reverse, u16 cell, u8 side,
                   UnkShape_l26f790* shape, void* used, u32 cell_flags, u32 neighbour_flags, UnkCells_l26f790* cells,
                   UnkSides_l26f790* sides, UnkSides_l26f790* side_keys, UnkSides_l26f790* cell_keys,
                   bool* to_forward, u16& to_cell, u8& to_side, base::math::CVector2D& to_point);
