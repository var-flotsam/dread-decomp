// navmesh::CNavMesh: whether going round the corner after side `*side` of cell `*cell` (forwards or
// backwards) through crossable edges leads somewhere other than the start edge's neighbour; true for an id
// out of range or a side that cannot be crossed with `flags`.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkNavEdgeRecord.h"
#include "game/UnkNavMeshCell.h"
#include "game/navmesh/UnkNavCellSlot_l27b144.h"
#include "types.h"

using Cell = UnkNavMeshCell;
using Edge = UnkNavMeshEdge;


struct UnkNavMesh_l27d180 {
    u8 pad_0x0[0x290];
    UnkNavCellSlot_l27b144* cells;      // +0x290
    u32 cell_count;                     // +0x298
};

// An edge with the neighbour's side (+0x4), which UnkNavMeshEdge leaves in its padding.
static inline const UnkNavEdgeRecord* L(const Edge* e) {
    return reinterpret_cast<const UnkNavEdgeRecord*>(e);
}

// The number of sides of a cell: the header's byte is the low byte of a word.
static inline u8 SideCount(const Cell* c) { return (u8)*reinterpret_cast<const u32*>(&c->field_0x10); }

// The next side of `c` going round it forwards or backwards.
static inline u8 StepSide(const Cell* c, u8 side, bool forward) {
    if (forward)
        return SideCount(c) - 1 == side ? 0 : side + 1;
    if (side == 0)
        side = SideCount(c);
    return side - 1;
}

static inline Edge* StepEdge(Cell* c, u8 side, bool forward) {
    u8 next = StepSide(c, side, forward);
    return fn_71002afbe4(c, &next);
}

bool fn_710027d180(UnkNavMesh_l27d180* self, const u16* cell, const u8* side, bool forward, u32 flags) {
    if (*cell >= self->cell_count)
        return true;
    Cell* c = &self->cells[*cell].cell;
    if (*side >= c->field_0x10)
        return true;
    Edge* start = fn_71002afbe4(c, side);
    if (!fn_71002afcd8(c, start, flags))
        return true;
    Edge* edge = StepEdge(c, *side, forward);
    if (!fn_71002afcd8(c, edge, flags))
        return true;
    // Walk round the corner from neighbour to neighbour until back at the start edge's neighbour or at an
    // edge that cannot be crossed.
    u16 next_cell = L(edge)->neighbour;
    u8 next_side = L(edge)->field_0x4;
    u16 current;
    bool crossable;
    do {
        current = next_cell;
        if (start->field_0x2 == current)
            break;
        Cell* next_c = &self->cells[current].cell;
        u8 step = StepSide(next_c, next_side, forward);
        Edge* e = fn_71002afbe4(next_c, &step);
        crossable = fn_71002afcd8(next_c, e, flags);
        next_cell = L(e)->neighbour;
        next_side = L(e)->field_0x4;
    } while (crossable);
    return start->field_0x2 != current;
}
