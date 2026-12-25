// navmesh::CNavMesh: from one cell, records every cell reachable through linked sides that is in the
// allowed list and passes the flags, each one once.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <algorithm>
#include <new>
#include "base/UnkCountedArray.h"
#include "game/UnkNavMeshCell.h"
#include "game/UnkTU367.h"
#include "types.h"

struct UnkNavMesh;

namespace {

using UnkCellIds_l27afe0 = base::UnkCountedArray<u16, 1>;

struct UnkCellSlot_l27afe0 {
    u8 data[0x70];
};

struct UnkMesh_l27afe0 {
    u8 pad_0x0[0x290];
    UnkCellSlot_l27afe0* cells;  // +0x290
};

// What the walk reads of a side's edge: the cell on the other side and the link kind (0xff: none).
struct UnkEdgeLink_l27afe0 {
    u8 pad_0x0[0x2];
    u16 neighbor;
    u8 kind;
};

}  // namespace

void fn_710027afe0(UnkNavMesh* navmesh, u16 cell_id, u32 flags, UnkCellIds_l27afe0* allowed,
                   UnkCellIds_l27afe0* visited) {
    if (std::find(allowed->begin(), allowed->end(), cell_id) == allowed->end())
        return;
    UnkNavMeshCell* cell =
        reinterpret_cast<UnkNavMeshCell*>(&reinterpret_cast<UnkMesh_l27afe0*>(navmesh)->cells[cell_id]);
    if (!fn_71002af6fc(reinterpret_cast<UnkRegion_710027a41c*>(cell), flags))
        return;
    if (std::find(visited->begin(), visited->end(), cell_id) != visited->end())
        return;
    new (visited->end()) u16(cell_id);
    ++visited->count;
    for (u8 side = 0; side < cell->field_0x10; ++side) {
        const UnkEdgeLink_l27afe0* link =
            reinterpret_cast<const UnkEdgeLink_l27afe0*>(fn_71002afbe4(cell, &side));
        if (link->neighbor != 0xffff && link->kind != 0xff)
            fn_710027afe0(navmesh, link->neighbor, flags, allowed, visited);
    }
}
