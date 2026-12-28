// navmesh::CNavMesh (tools/tu_map.py unit 355): from one cell, visits every cell reachable through
// linked sides that is in an allowed list and passes the flags, recording each one once.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <algorithm>
#include "game/UnkNavMeshCell.h"
#include "game/UnkTU367.h"
#include "types.h"

struct UnkNavMesh;

// A list of cell ids: the count, then the ids.
struct UnkNavCellIdList {
    u32 count;
    u16 ids[1];

    u16* begin() { return ids; }
    u16* end() { return ids + count; }
};

struct UnkNavCellSlotAfe0 {
    UnkNavMeshCell cell;
    u8 pad[0x70 - sizeof(UnkNavMeshCell)];
};

struct UnkNavMeshAfe0 {
    u8 pad_0x0[0x290];
    UnkNavCellSlotAfe0* cells;  // +0x290
};

// What the walk reads of a side's edge: the cell on the other side and the link kind (0xff: none).
struct UnkNavEdgeLinkAfe0 {
    u8 pad_0x0[0x2];
    u16 neighbor;
    u8 kind;
};

void fn_710027afe0(UnkNavMesh* navmesh, u16 cell_id, u32 flags, UnkNavCellIdList* allowed,
                   UnkNavCellIdList* visited) {
    if (std::find(allowed->begin(), allowed->end(), cell_id) == allowed->end())
        return;
    UnkNavMeshCell* cell = &reinterpret_cast<UnkNavMeshAfe0*>(navmesh)->cells[cell_id].cell;
    if (!fn_71002af6fc(reinterpret_cast<UnkRegion_710027a41c*>(cell), flags))
        return;
    if (std::find(visited->begin(), visited->end(), cell_id) != visited->end())
        return;
    visited->ids[visited->count++] = cell_id;
    for (u8 side = 0; side < cell->field_0x10; ++side) {
        const UnkNavEdgeLinkAfe0* link = reinterpret_cast<const UnkNavEdgeLinkAfe0*>(fn_71002afbe4(cell, &side));
        if (link->neighbor != 0xffff && link->kind != 0xff)
            fn_710027afe0(navmesh, link->neighbor, flags, allowed, visited);
    }
}
