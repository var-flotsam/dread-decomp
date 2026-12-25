// CCharClassBaseTriggerComponent's unit (tools/tu_map.py unit 1562): an entry leaves the trigger. The
// trigger is told through its virtual 0x1a0 (the kept player name is cleared for the player) and the
// last entry of the list (+0xa8) is moved into the entry's place.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU2553.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

#include <new>

using base::global::CStrId;

// A weak reference and three words after it (the same record as CTriggerComponent's, in
// src/game/CTriggerComponent/CTriggerComponent_WeakRecord_ovb0067.cpp).
struct UnkBaseTriggerWeakRecord {
    WeakHandle* handle;
    u32 field_0x8;
    u32 field_0xc;
    u32 field_0x10;

    // The copy-assignment, out of line (fn_7100a495e4): the handle of the other's target is taken
    // (created on first use) unless both are the same record.
    UnkBaseTriggerWeakRecord& operator=(const UnkBaseTriggerWeakRecord& other) asm("fn_7100a495e4");
};

struct UnkTriggerInfo_la47170 {
    u32 field_0x0;
    u32 field_0x4;
    u32 field_0x8;

    UnkTriggerInfo_la47170() = default;
    UnkTriggerInfo_la47170(const UnkTriggerInfo_la47170& other)
        : field_0x0(other.field_0x0), field_0x4(other.field_0x4), field_0x8(other.field_0x8) {}
};

// A counted reference to a weak handle.
struct UnkHandleRef_la47170 {
    WeakHandle* handle;

    UnkHandleRef_la47170() = default;
    UnkHandleRef_la47170(const UnkHandleRef_la47170& other) : handle(nullptr) {
        AssignRef(&handle, other.handle);
    }
    ~UnkHandleRef_la47170() {
        if (WeakHandle* p = handle) {
            if (--p->ref_count == 0)
                p->vf_0x10();
        }
    }
};

struct UnkTriggerEntry_la47170 {
    UnkHandleRef_la47170 ref;
    UnkTriggerInfo_la47170 info;

    void MoveFrom(const UnkTriggerEntry_la47170& other) {
        *reinterpret_cast<UnkBaseTriggerWeakRecord*>(this) =
            *reinterpret_cast<const UnkBaseTriggerWeakRecord*>(&other);
    }
};

// The entries: a count and room for 32 of them, 4-byte aligned.
#pragma pack(push, 4)
struct UnkTriggerEntryList_la47170 {
    u32 count;
    UnkTriggerEntry_la47170 storage[32];

    UnkTriggerEntry_la47170* items() { return storage; }
    UnkTriggerEntry_la47170* end() { return items() + count; }

    // New entries are empty ones; entries past the new count are destroyed.
    void Resize(u32 n) {
        if (n > count) {
            for (u64 i = count; i < n; ++i)
                new (&items()[i]) UnkTriggerEntry_la47170();
        } else {
            for (u64 i = n; i < count; ++i)
                items()[i].~UnkTriggerEntry_la47170();
        }
        count = n;
    }

    // Moves the last entry into `pos` and drops the last; `pos` then holds the next entry.
    UnkTriggerEntry_la47170* Erase(UnkTriggerEntry_la47170* pos) {
        UnkTriggerEntry_la47170* last = end() - 1;
        if (last != pos)
            pos->MoveFrom(*last);
        Resize(count - 1);
        return pos;
    }
};
#pragma pack(pop)

struct UnkTriggerComponent_la47170;

struct UnkTriggerComponentVtbl_la47170 {
    void* pad_0x0[0x1a0 / 8];
    void (*vf_0x1a0)(UnkTriggerComponent_la47170* self, UnkWeakTarget* actor, UnkTriggerInfo_la47170* info);
};

struct UnkTriggerComponent_la47170 {
    UnkTriggerComponentVtbl_la47170* vtable;
    u8 pad_0x8[0xa0];
    UnkTriggerEntryList_la47170 entries;  // 0xa8
    u8 pad_0x3ac[0x9b0 - 0x3ac];
    CStrId player_name;  // 0x9b0

    void vf_0x1a0(UnkWeakTarget* actor, UnkTriggerInfo_la47170* info) { vtable->vf_0x1a0(this, actor, info); }

    // The player's name is no longer kept once it leaves.
    void OnExit(UnkWeakTarget* actor, UnkTriggerInfo_la47170* info) {
        if (actor == reinterpret_cast<UnkWeakTarget*>(fn_7100dec788(g_unk_7101d47310)))
            player_name = g_empty_str_id;
        vf_0x1a0(actor, info);
    }
};
static_assert(__builtin_offsetof(UnkTriggerComponent_la47170, player_name) == 0x9b0, "layout");

// The trigger and its entries as the unit's destructor names them
// (src/game/CCharClassBaseTriggerComponent/CCharClassBaseTriggerComponent_Dtor_la46b64.cpp).
struct UnkBaseTrigger_la46b64;
struct UnkTriggerEntry_la46b64;

// `position` is the caller's iterator, moved to the next entry.
void fn_7100a47170(UnkBaseTrigger_la46b64* trigger, UnkTriggerEntry_la46b64** position) {
    UnkTriggerComponent_la47170* self = reinterpret_cast<UnkTriggerComponent_la47170*>(trigger);
    UnkTriggerEntry_la47170** it = reinterpret_cast<UnkTriggerEntry_la47170**>(position);
    UnkTriggerEntry_la47170 entry = **it;
    if (entry.ref.handle) {
        if (UnkWeakTarget* actor = entry.ref.handle->target)
            self->OnExit(actor, &entry.info);
    }
    *it = self->entries.Erase(*it);
}
