// navmesh::CNavMesh: walks round a corner of a cell, from side to side across the neighbouring cells,
// until it meets a side parallel to the first one. Names and layouts are placeholders.
#include "base/math/IsNear.h"
#include "game/UnkNavMeshCell.h"
#include "types.h"

// A cell as the walk reads it: the side count as a whole word.
struct UnkNavMeshCellWalk_l279fac {
    u8 pad_0x0[0x10];
    u32 side_count;
    u8 pad_0x14[0x70 - 0x14];

    u8 SideCount() const { return side_count; }
};
static_assert(sizeof(UnkNavMeshCellWalk_l279fac) == 0x70, "UnkNavMeshCellWalk_l279fac layout");

struct UnkNavMesh_l279fac {
    u8 pad_0x0[0x290];
    UnkNavMeshCellWalk_l279fac* cells;  // +0x290
    u32 cell_count;                     // +0x298
};

struct UnkNavMesh;

static inline UnkNavMeshCell* AsCell(UnkNavMeshCellWalk_l279fac* cell) {
    return reinterpret_cast<UnkNavMeshCell*>(cell);
}

static inline u8 NextSide(const UnkNavMeshCellWalk_l279fac* cell, u8 side) {
    return static_cast<u8>(cell->side_count) - 1 == side ? 0 : side + 1;
}

static inline u8 PrevSide(const UnkNavMeshCellWalk_l279fac* cell, u8 side) {
    return (side != 0 ? side : cell->side_count) - 1;
}

static inline bool IsParallel(const UnkNavMeshEdge* a, const UnkNavMeshEdge* b) {
    return IsNear(a->field_0xc * b->field_0xc + a->field_0x10 * b->field_0x10, 1.0f);
}

bool fn_7100279fac(UnkNavMesh* self, const u16* cell, const u8* side, bool forward, u32 flags, u16* out_cell,
                   u8* out_side) {
    UnkNavMesh_l279fac* mesh = reinterpret_cast<UnkNavMesh_l279fac*>(self);
    if (*cell >= mesh->cell_count)
        return false;
    UnkNavMeshCellWalk_l279fac* first = &mesh->cells[*cell];
    if (*side >= first->SideCount())
        return false;
    UnkNavMeshEdge* edge = fn_71002afbe4(AsCell(first), side);
    u8 next_side = forward ? NextSide(first, *side) : PrevSide(first, *side);
    UnkNavMeshEdge* other = fn_71002afbe4(AsCell(first), &next_side);
    if (IsParallel(other, edge)) {
        *out_cell = *cell;
        *out_side = other->index;
        return true;
    }
    UnkNavMeshCellWalk_l279fac* current = first;
    while (fn_71002afcd8(AsCell(current), other, flags)) {
        u16 id = other->field_0x2;
        if (id == edge->field_0x2)
            break;
        current = &mesh->cells[id];
        u8 step = forward ? NextSide(current, other->pad_0x4[0]) : PrevSide(current, other->pad_0x4[0]);
        other = fn_71002afbe4(AsCell(current), &step);
        if (IsParallel(other, edge)) {
            *out_cell = id;
            *out_side = other->index;
            return true;
        }
    }
    return false;
}
