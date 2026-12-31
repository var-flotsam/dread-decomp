// UnkTU367: the crossing test of a navigation cell's edge: whether the cell on the other side lets the crossing
// through for the given flags (its tile's query state, a door that fn_71008d0db4 accepts, its own flag).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CBreakableTileGroup.h"
#include "game/UnkNavMeshCell.h"
#include "game/UnkTU1376.h"
#include "game/UnkTU367.h"
#include "game/UnkTU372.h"
#include "game/navmesh/UnkNavMeshItem_0x124.h"
#include "types.h"

// The members of a cell this function reads beyond game/UnkNavMeshCell.h's.
struct UnkCellView_l2afcd8 {
    u8 pad_0x0[0x58];
    UnkNavMesh* mesh;  // 0x58
    u8 blocked;        // 0x60
    u8 pad_0x61[0x7];
    UnkNavMeshItem_0x124* tile;  // 0x68

    // The object that answers for the state of the cell's tile, or null.
    UnkQueryObj* Query() const { return tile ? fn_71002b37d8(tile) : nullptr; }
};

// The members of an edge this function reads beyond game/UnkNavMeshCell.h's.
struct UnkEdgeView_l2afcd8 {
    u8 index;  // 0x0
    u8 pad_0x1;
    u16 neighbour;  // 0x2
    u8 field_0x4;   // 0x4
};

// Whether the link leads to a door that fn_71008d0db4 accepts.
static inline bool IsLocked_l2afcd8(const UnkNavMeshItemEntry& link) {
    if (!link.handle || !link.handle->target)
        return false;
    UnkDoorLock* door = fn_71002af860(link.handle->target);
    return door && fn_71008d0db4(reinterpret_cast<UnkDoorLife_l8d0250*>(door));
}

bool fn_71002afcd8(UnkNavMeshCell* cell_, UnkNavMeshEdge* edge_, u32 flags) {
    const auto* cell = reinterpret_cast<const UnkCellView_l2afcd8*>(cell_);
    const auto* edge = reinterpret_cast<const UnkEdgeView_l2afcd8*>(edge_);
    if (!cell->mesh)
        return false;
    if (edge->index == 0xff)
        return false;
    if (edge->neighbour == 0xffff || edge->field_0x4 == 0xff)
        return false;

    const auto* other =
        reinterpret_cast<const UnkCellView_l2afcd8*>(fn_710027a33c(cell->mesh, edge->neighbour));
    if (flags & 1)
        return true;

    bool open = true;
    if (flags & 2) {
        if (UnkQueryObj* query = other->Query()) {
            if (fn_7100c9e960(query) == 1)
                open = false;
        }
    }
    if ((flags & 4) && open) {
        if (UnkQueryObj* query = other->Query()) {
            if (fn_7100c9e960(query) == 7)
                open = false;
        }
    }
    if ((flags & 8) && open) {
        if (UnkQueryObj* query = other->Query()) {
            if (fn_7100c9e960(query) == 2)
                open = false;
        }
    }
    if ((flags & 0x10) && open) {
        if (UnkNavMeshItem_0x124* tile = other->tile) {
            for (const UnkNavMeshItemEntry& link : tile->entries) {
                if (IsLocked_l2afcd8(link)) {
                    open = false;
                    break;
                }
            }
        }
    }
    return !open || other->blocked;
}
