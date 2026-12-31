// UnkTU367: whether a navigation cell can be used under the given flags: by its own flag (nonzero: open), by the
// state of its tile's query object, or (flag bit 4) by a door among the tile's links that fn_71008d0db4 accepts.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CBreakableTileGroup.h"
#include "game/UnkTU1376.h"
#include "game/UnkTU367.h"
#include "game/UnkTU372.h"
#include "game/navmesh/UnkNavMeshItem_0x124.h"
#include "types.h"

struct UnkRegionView_l2af6fc {
    u8 pad_0x0[0x60];
    u8 blocked;  // 0x60
    u8 pad_0x61[0x7];
    UnkNavMeshItem_0x124* tile;  // 0x68

    // `result`, or whether the tile's query object is in `state`; false without one.
    bool TileInState(bool result, u32 state) const {
        if (!tile)
            return false;
        UnkQueryObj* query = fn_71002b37d8(tile);
        if (!query)
            return false;
        return result | (fn_7100c9e960(query) == state);
    }
};

// Whether the link leads to a door that fn_71008d0db4 accepts.
static inline bool IsLocked_l2af6fc(const UnkNavMeshItemEntry& link) {
    if (!link.handle || !link.handle->target)
        return false;
    UnkDoorLock* door = fn_71002af860(link.handle->target);
    return door && fn_71008d0db4(reinterpret_cast<UnkDoorLife_l8d0250*>(door));
}

bool fn_71002af6fc(UnkRegion_710027a41c* region_, u32 flags) {
    const auto* region = reinterpret_cast<const UnkRegionView_l2af6fc*>(region_);
    bool result = region->blocked;
    if (!result) {
        result = flags & 1;
        if ((flags & 3) == 2)
            result = region->TileInState(result, 1);
        if (!result && (flags & 4))
            result = region->TileInState(result, 7);
        if (!result && (flags & 8))
            result = region->TileInState(result, 2);
        if (!result && (flags & 0x10)) {
            if (UnkNavMeshItem_0x124* tile = region->tile) {
                for (const UnkNavMeshItemEntry& link : tile->entries) {
                    if (IsLocked_l2af6fc(link)) {
                        result = true;
                        break;
                    }
                }
            }
        }
    }
    return result || region->blocked;
}
