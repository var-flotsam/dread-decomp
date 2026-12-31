// UnkTU372: whether a navigation tile lets a path through under the given flags (its callers ask it of both ends of a
// link): always while its list of names at +0x18 is empty, else as the flags allow for the state of its query object
// or (flag 0x10) for a door among its links that fn_71008d0db4 accepts.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CBTObserverComponent.h"
#include "game/CBreakableTileGroup.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU1376.h"
#include "game/UnkTU367.h"
#include "game/UnkTU39.h"
#include "types.h"

struct UnkNavCellData_a1644;

struct UnkLinkTarget_l2b361c {
    u8 pad_0x0[0x10];
    UnkWeakTarget* target;  // 0x10
};

struct UnkLink_l2b361c {
    u64 field_0x0;
    UnkLinkTarget_l2b361c* link;  // 0x8
    u8 pad_0x10[0x8];

    // Whether the link leads to a door that fn_71008d0db4 accepts.
    bool IsLocked() const {
        if (!link || !link->target)
            return false;
        UnkDoorLock* door = fn_71002af860(link->target);
        return door && fn_71008d0db4(reinterpret_cast<UnkDoorLife_l8d0250*>(door));
    }
};

struct UnkTile_l2b361c {
    u8 pad_0x0[0x18];
    u8 timer[0x10c];                           // 0x18
    u32 link_count;                            // 0x124
    u8 link_storage[0xc4];                     // 0x128: room for the links, built in place as they are added
    u16 group_id;                              // 0x1ec
    u8 sub_id;                                 // 0x1ee

    const UnkLink_l2b361c* begin() const { return reinterpret_cast<const UnkLink_l2b361c*>(link_storage); }
    const UnkLink_l2b361c* end() const { return begin() + link_count; }

    // The object that answers for the tile's state, or null.
    UnkQueryObj* Query() const {
        if (!group_id)
            return nullptr;
        void* group = fn_7100ca719c(g_unk_7101d47310->field_0x1af8, group_id);
        if (!group)
            return nullptr;
        return reinterpret_cast<UnkQueryObj*>(fn_7100ca1ea8(group, sub_id));
    }

    // `result`, or whether the tile's query object is in `state`; false without one.
    bool InState(bool result, u32 state) const {
        UnkQueryObj* query = Query();
        if (!query)
            return false;
        return result | (fn_7100c9e960(query) == state);
    }
};
static_assert(__builtin_offsetof(UnkTile_l2b361c, link_storage) == 0x128, "UnkTile_l2b361c layout");
static_assert(__builtin_offsetof(UnkTile_l2b361c, group_id) == 0x1ec, "UnkTile_l2b361c layout");

u32 fn_71002b361c(UnkNavCellData_a1644* data, u32 flags) {
    UnkTile_l2b361c* tile = reinterpret_cast<UnkTile_l2b361c*>(data);
    const bool waiting = !fn_710002fb70(tile->timer);
    if (waiting)
        return true;
    bool result = flags & 1;
    if ((flags & 3) == 2)
        result = tile->InState(result, 1);
    if (!result && (flags & 4))
        result = tile->InState(result, 7);
    if (!result && (flags & 8))
        result = tile->InState(result, 2);
    if (!result && (flags & 0x10)) {
        for (const UnkLink_l2b361c& link : *tile) {
            if (link.IsLocked())
                return true;
        }
    }
    return result | waiting;
}
