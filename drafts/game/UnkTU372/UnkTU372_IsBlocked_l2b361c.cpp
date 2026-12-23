// Unit 372 (no reliable name): tests a set of condition flags against a keyed owner; the answer is true when the
// key list is not ready, a flag holds, or one of the owner's linked entries reports a lock. Names and layouts are placeholders.
#include "game/CBTObserverComponent.h"
#include "game/CBreakableTileGroup.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU1376.h"
#include "game/UnkTU367.h"
#include "game/UnkTU372.h"
#include "game/UnkTU39.h"
#include "types.h"

#include "../../../src/game_s7/UnkIter.h"

struct UnkLinkSlot_l2b361c {
    struct Target {
        u8 pad_0x0[0x10];
        UnkWeakTarget* field_0x10;
    };
    Target* target;  // 0x0
    u8 pad_0x8[0x10];

    // The lock of the linked entry, or null.
    UnkDoorLock* Lock() const {
        if (!target || !target->field_0x10)
            return nullptr;
        return fn_71002af860(target->field_0x10);
    }
};

struct UnkCondOwner_l2b361c {
    u8 pad_0x0[0x18];
    u8 keys[0x10];  // 0x18
    u8 pad_0x28[0xfc];
    u32 link_count;  // 0x124
    u8 pad_0x128[0x8];
    u8 links[0xbc];  // 0x130: link_count slots
    u16 field_0x1ec;
    u8 field_0x1ee;

    UnkIter<UnkLinkSlot_l2b361c> begin() { return UnkIter<UnkLinkSlot_l2b361c>{reinterpret_cast<UnkLinkSlot_l2b361c*>(links)}; }
    UnkIter<UnkLinkSlot_l2b361c> end() { return begin() + link_count; }
};

// The entry the owner points at, or null.
static inline UnkQueryObj* FindEntryInfo(UnkCondOwner_l2b361c* self) {
    if (!self->field_0x1ec)
        return nullptr;
    void* entry = fn_7100ca719c(g_unk_7101d47310->field_0x1af8, self->field_0x1ec);
    if (!entry)
        return nullptr;
    return reinterpret_cast<UnkQueryObj*>(fn_7100ca1ea8(entry, self->field_0x1ee));
}

bool fn_71002b361c(UnkNavCellData_a1644* data, u32 flags) {
    UnkCondOwner_l2b361c* self = reinterpret_cast<UnkCondOwner_l2b361c*>(data);
    const bool not_ready = !fn_710002fb70(self->keys);
    if (not_ready)
        return true;
    bool hit = false;
    if ((flags & 3) == 2) {
        if (UnkQueryObj* info = FindEntryInfo(self)) {
            const bool set = flags & 1;
            hit = fn_7100c9e960(info) == 1 || set;
        }
    } else {
        hit = flags & 1;
    }
    if (!hit && (flags & 4)) {
        if (UnkQueryObj* info = FindEntryInfo(self))
            hit |= fn_7100c9e960(info) == 7;
    }
    if (!hit && (flags & 8)) {
        if (UnkQueryObj* info = FindEntryInfo(self))
            hit |= fn_7100c9e960(info) == 2;
    }
    if (!hit && (flags & 16)) {
        // Whether one of the owner's linked entries reports a lock.
        for (UnkLinkSlot_l2b361c& slot : *self) {
            if (UnkDoorLock* lock = slot.Lock())
                if (fn_71008d0db4(reinterpret_cast<UnkDoorLife_l8d0250*>(lock)))
                    return true;
        }
    }
    return hit | not_ready;
}
