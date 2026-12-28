// CTriggerComponent's unit (tools/tu_map.py unit 1578): drops an actor from the trigger, if it has a record
// there. The record is removed, the actor's list of triggers and, for the player, the game manager are
// updated.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkLinkedList.h"
#include "base/global/CStrId.h"
#include "game/CPlayerInfo.h"
#include "game/CTriggerComponent.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU2553.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

#include <algorithm>
#include <new>

using base::global::CStrId;

struct UnkTriggerActor_la5f960;

// The trigger component an actor has at +0x1e8, as read here.
struct UnkTriggerState_la5f960 {
    u8 pad_0x0[0x238];
    bool active;  // 0x238
    u8 pad_0x239[5];
    u8 flags;  // 0x23e
};

struct UnkTriggerNode_la5f960 {
    UnkTriggerActor_la5f960* actor;
    UnkTriggerNode_la5f960* next;
};

struct UnkTriggerActor_la5f960 {
    u8 pad_0x0[0x1e8];
    UnkTriggerState_la5f960* trigger;  // 0x1e8
    u8 pad_0x1f0[0x130];
    base::UnkLinkedList<UnkTriggerNode_la5f960> triggers;  // 0x320
};
static_assert(__builtin_offsetof(UnkTriggerActor_la5f960, triggers) == 0x320, "layout");

struct UnkTriggerInfo_la5f960;

// A weak reference and three words after it.
struct UnkTriggerWeakRecord_ovb0067 {
    WeakHandle* handle;
    u32 field_0x8;
    u32 field_0xc;
    u32 field_0x10;

    // The copy-assignment, out of line (fn_7100a64a58): the handle of the other's target is taken
    // (created on first use) unless both are the same record.
    UnkTriggerWeakRecord_ovb0067& operator=(const UnkTriggerWeakRecord_ovb0067& other) asm("fn_7100a64a58");
};

// A record of an actor inside the trigger: it drops its reference when destroyed.
struct UnkTriggerRecord_la5f960 : UnkTriggerWeakRecord_ovb0067 {
    ~UnkTriggerRecord_la5f960() {
        if (WeakHandle* h = handle) {
            if (--h->ref_count == 0)
                h->vf_0x10();
        }
    }

    UnkTriggerActor_la5f960* Actor() const {
        return reinterpret_cast<UnkTriggerActor_la5f960*>(handle ? handle->target : nullptr);
    }
};

// Raw room for one record, in words: the records are only 4-byte aligned.
struct UnkTriggerRecordSlot_la5f960 {
    u32 words[sizeof(UnkTriggerRecord_la5f960) / sizeof(u32)];
};

// The inline array of records: its count and its storage.
struct UnkTriggerRecords_la5f960 {
    u32 count;
    UnkTriggerRecordSlot_la5f960 slots[16];  // 0x4

    UnkTriggerRecord_la5f960* begin() { return reinterpret_cast<UnkTriggerRecord_la5f960*>(slots[0].words); }
    UnkTriggerRecord_la5f960* end() { return begin() + count; }
    UnkTriggerRecord_la5f960& operator[](u64 i) { return reinterpret_cast<UnkTriggerRecord_la5f960&>(slots[i]); }

    void Resize(u32 n) {
        if (n < count) {
            for (u64 i = n; i < count; ++i)
                (*this)[i].~UnkTriggerRecord_la5f960();
        } else {
            for (u64 i = count; i < n; ++i)
                new (&(*this)[i]) UnkTriggerRecord_la5f960();
        }
        count = n;
    }

    // Removes `pos`, moving the last record into its place.
    void Erase(UnkTriggerRecord_la5f960* pos) {
        UnkTriggerRecord_la5f960* last = end() - 1;
        if (last != pos)
            *pos = *last;
        Resize(count - 1);
    }
};
static_assert(sizeof(UnkTriggerRecords_la5f960) == 0x184, "layout");

struct UnkTriggerComponent_la5f960;

struct UnkTriggerComponentVtbl_la5f960 {
    void* pad_0x0[0x188 / 8];
    void (*vf_0x188)(UnkTriggerComponent_la5f960* self, UnkTriggerActor_la5f960* actor,
                     const UnkTriggerInfo_la5f960* info);
    void* pad_0x190[2];
    void (*vf_0x1a0)(UnkTriggerComponent_la5f960* self, UnkTriggerActor_la5f960* actor,
                     const UnkTriggerInfo_la5f960* info);
};

struct UnkTriggerComponent_la5f960 {
    UnkTriggerComponentVtbl_la5f960* vtable;
    u8 pad_0x8[0x28];
    UnkTriggerActor_la5f960* owner;  // 0x30
    u8 pad_0x38[0x28];
    UnkTriggerRecords_la5f960 records;  // 0x60
    u8 pad_0x1e4[4];
    CStrId player_name;  // 0x1e8

    void vf_0x188(UnkTriggerActor_la5f960* actor, const UnkTriggerInfo_la5f960* info) {
        vtable->vf_0x188(this, actor, info);
    }
    void vf_0x1a0(UnkTriggerActor_la5f960* actor, const UnkTriggerInfo_la5f960* info) {
        vtable->vf_0x1a0(this, actor, info);
    }
};
static_assert(__builtin_offsetof(UnkTriggerComponent_la5f960, player_name) == 0x1e8, "layout");

static inline bool IsPlayer(const UnkTriggerActor_la5f960* actor) {
    return fn_7100dec788(g_unk_7101d47310) == reinterpret_cast<const UnkPlayer*>(actor);
}

// Whether the player is still allowed after one more trigger: an active one must have a flag of 0x12.
static inline bool StaysAllowed(bool allowed, const UnkTriggerState_la5f960* state) {
    if (!allowed || (state->active && !(state->flags & 0x12)))
        return false;
    return true;
}

// The game manager's part at +0x38 that the player's trigger state goes to.
static inline char* TriggerState() {
    return reinterpret_cast<char*>(g_unk_7101d47310->field_0x38);
}

void fn_7100a5f960(UnkTriggerComponent_la5f960* self, UnkTriggerActor_la5f960* actor) {
    UnkTriggerRecord_la5f960* it = std::find_if(self->records.begin(), self->records.end(),
                                                [actor](const UnkTriggerRecord_la5f960& record) {
                                                    return record.handle && record.Actor() == actor;
                                                });
    if (it == self->records.end())
        return;

    if (fn_7100df5c38(g_unk_7101d47310, actor))
        self->player_name = g_empty_str_id;

    self->records.Erase(it);
    self->vf_0x188(actor, nullptr);

    UnkTriggerNode_la5f960* node = actor->triggers.head;
    while (node && node->actor != self->owner)
        node = node->next;
    if (node)
        actor->triggers.Remove(node);

    if (IsPlayer(actor)) {
        bool allowed = true;
        bool active = false;
        for (UnkTriggerNode_la5f960* n = actor->triggers.head; n; n = n->next) {
            UnkTriggerState_la5f960* state = n->actor->trigger;
            if (state) {
                allowed = StaysAllowed(allowed, state);
                active = active || state->active;
                // Once it is not allowed and one is active, no other trigger changes the result.
                bool can_change = allowed || !active;
                if (!can_change)
                    break;
            }
        }
        fn_7100f0e208(TriggerState(), allowed);
        fn_7100f0e21c(TriggerState(), active);
    }

    if (self->records.count == 0)
        self->vf_0x1a0(actor, nullptr);
}
