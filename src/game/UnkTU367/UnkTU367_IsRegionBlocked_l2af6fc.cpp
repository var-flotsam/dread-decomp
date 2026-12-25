// UnkTU367: whether a navigation region counts as blocked for the given flags: by its own flag, by the
// state of its tile's query object, or (flag bit 4) by a locked door among the tile's links.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CBreakableTileGroup.h"
#include "game/UnkTU1376.h"
#include "game/UnkTU367.h"
#include "game/UnkTU372.h"
#include "types.h"

struct UnkLinkTarget_l2af6fc {
    u8 pad_0x0[0x10];
    UnkWeakTarget* target;  // 0x10
};

struct UnkLink_l2af6fc {
    u64 field_0x0;
    UnkLinkTarget_l2af6fc* link;  // 0x8
    u8 pad_0x10[0x8];
};

struct UnkTile_l2af6fc {
    u8 pad_0x0[0x124];
    u32 link_count;  // 0x124
    u8 link_storage[sizeof(UnkLink_l2af6fc)];  // 0x128: room for the links, built in place as they are added

    const UnkLink_l2af6fc* begin() const { return reinterpret_cast<const UnkLink_l2af6fc*>(link_storage); }
    const UnkLink_l2af6fc* end() const { return begin() + link_count; }
};
static_assert(__builtin_offsetof(UnkTile_l2af6fc, link_storage) == 0x128, "UnkTile_l2af6fc layout");

struct UnkRegionView_l2af6fc {
    u8 pad_0x0[0x60];
    u8 blocked;  // 0x60
    u8 pad_0x61[0x7];
    UnkTile_l2af6fc* tile;  // 0x68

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

// Whether the link leads to a door that is locked.
inline bool IsLocked_l2af6fc(const UnkLink_l2af6fc& link) {
    if (!link.link || !link.link->target)
        return false;
    UnkDoorLock* door = fn_71002af860(link.link->target);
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
            if (const UnkTile_l2af6fc* tile = region->tile) {
                for (const UnkLink_l2af6fc& link : *tile) {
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
