// navmesh::CFixedDynamicSmartLinkRule's unit: follows the parts of a rule's shape from the last to the first, each
// from the side where the one before it ended, and each with its own parts in turn.
// Names and layouts are placeholders.
#include "base/math/CVector.h"
#include "types.h"

using base::math::CVector2D;

struct UnkRule_l26f790;
struct UnkNavMesh;
struct UnkCells_l26f790;
struct UnkSides_l26f790;

struct UnkShape_l26f790 {
    u8 pad_0x0[0x10];
    UnkShape_l26f790* children;  // 0x10
    u32 child_count;             // 0x18
    u8 pad_0x1c[0x34];
};
static_assert(sizeof(UnkShape_l26f790) == 0x50, "UnkShape_l26f790 layout");

bool fn_71002707c0(UnkRule_l26f790* self, UnkNavMesh* mesh, u32 flags, bool backwards, bool* forward, bool reverse,
                   u16 cell, u8 side, UnkShape_l26f790* shape, void* used, u32 cell_flags, u32 neighbour_flags,
                   UnkCells_l26f790* cells, UnkSides_l26f790* sides, UnkSides_l26f790* side_keys,
                   UnkSides_l26f790* cell_keys, bool* to_forward, u16* to_cell, u8* to_side, CVector2D* to_point,
                   u16* last_cell, u8* last_side, bool field_0x70, u16* from_cell, u8* from_side,
                   CVector2D* from_point, bool field_0x90);

bool fn_71002714a0(UnkRule_l26f790* self, UnkNavMesh* mesh, u32 flags, bool forward, bool reverse, u16 cell, u8 side,
                   UnkShape_l26f790* shape, void* used, u32 cell_flags, u32 neighbour_flags, UnkCells_l26f790* cells,
                   UnkSides_l26f790* sides, UnkSides_l26f790* side_keys, UnkSides_l26f790* cell_keys,
                   bool* to_forward, u16* to_cell, u8* to_side, CVector2D* to_point) {
    // Where the part before ended and which way it went on; each part sets them again first.
    u16 last_cell;
    u8 last_side;
    bool way;
    for (u32 i = shape->child_count - 1; i < shape->child_count; --i) {
        UnkShape_l26f790* child = &shape->children[i];
        last_cell = 0xffff;
        last_side = 0xff;
        way = forward;
        if (!fn_71002707c0(self, mesh, flags, forward, &way, reverse, cell, side, child, used, cell_flags,
                           neighbour_flags, cells, sides, side_keys, cell_keys, to_forward, to_cell, to_side,
                           to_point, &last_cell, &last_side, false, nullptr, nullptr, nullptr, false))
            return false;
        if (!fn_71002714a0(self, mesh, flags, way, reverse, last_cell, last_side, child, used, cell_flags,
                           neighbour_flags, cells, sides, side_keys, cell_keys, to_forward, to_cell, to_side,
                           to_point))
            return false;
    }
    return true;
}
