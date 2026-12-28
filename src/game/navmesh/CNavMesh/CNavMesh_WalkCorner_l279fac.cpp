// navmesh::CNavMesh: walks round a corner of a cell, from side to side across the neighbouring cells,
// until it meets a side parallel to the first one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/IsNear.h"
#include "game/UnkNavMeshCell.h"
#include "types.h"

struct UnkNavMesh;

struct UnkCellSlot_l279fac {
    UnkNavMeshCell cell;
    u8 pad[0x70 - sizeof(UnkNavMeshCell)];
};
static_assert(sizeof(UnkCellSlot_l279fac) == 0x70, "UnkCellSlot_l279fac layout");

// The mesh as far as this function reads it.
struct UnkMesh_l279fac {
    u8 pad_0x0[0x290];
    UnkCellSlot_l279fac* cells;  // +0x290
    u32 cell_count;              // +0x298
};

// The number of sides of a cell: the header's byte is the low byte of a word.
static inline u8 SideCount_7100279fac(const UnkNavMeshCell* c) {
    return (u8)*reinterpret_cast<const u32*>(&c->field_0x10);
}

// The next side of the cell going round it forwards or backwards.
static inline u8 StepSide_7100279fac(const UnkNavMeshCell* c, u8 side, bool forward) {
    if (forward)
        return SideCount_7100279fac(c) - 1 == side ? 0 : side + 1;
    if (side == 0)
        side = SideCount_7100279fac(c);
    return side - 1;
}

static inline UnkNavMeshEdge* StepEdge_7100279fac(UnkNavMeshCell* c, u8 side, bool forward) {
    u8 next = StepSide_7100279fac(c, side, forward);
    return fn_71002afbe4(c, &next);
}

static inline bool IsParallel_7100279fac(const UnkNavMeshEdge* a, const UnkNavMeshEdge* b) {
    return IsNear(a->field_0xc * b->field_0xc + a->field_0x10 * b->field_0x10, 1.0f);
}

bool fn_7100279fac(UnkNavMesh* self, const u16* cell, const u8* side, bool forward, u32 flags, u16* out_cell,
                   u8* out_side) {
    UnkMesh_l279fac* mesh = reinterpret_cast<UnkMesh_l279fac*>(self);
    if (*cell >= mesh->cell_count)
        return false;
    UnkNavMeshCell* first = &mesh->cells[*cell].cell;
    if (*side >= SideCount_7100279fac(first))
        return false;
    UnkNavMeshEdge* edge = fn_71002afbe4(first, side);
    UnkNavMeshEdge* other = StepEdge_7100279fac(first, *side, forward);
    if (IsParallel_7100279fac(other, edge)) {
        *out_cell = *cell;
        *out_side = other->index;
        return true;
    }
    if (!fn_71002afcd8(first, other, flags))
        return false;

    u16 id;
    for (;;) {
        id = other->field_0x2;
        if (id == edge->field_0x2)
            return false;
        u8 entry = other->pad_0x4[0];  // the side of the neighbour the edge is on
        UnkNavMeshCell* current = &mesh->cells[id].cell;
        u8 step = StepSide_7100279fac(current, entry, forward);
        other = fn_71002afbe4(current, &step);
        if (IsParallel_7100279fac(other, edge))
            break;
        if (!fn_71002afcd8(current, other, flags))
            return false;
    }
    *out_cell = id;
    *out_side = other->index;
    return true;
}
