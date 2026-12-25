// CTriggerComponent's unit (tools/tu_map.py unit 1578): an actor leaves the trigger. Its record is
// removed, the actor's list of triggers and, for the player, the game manager are updated.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkLinkedList.h"
#include "base/global/CStrId.h"
#include "game/CPlayerInfo.h"
#include "game/CTriggerComponent.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU2553.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

#include <new>

using base::global::CStrId;

struct UnkTriggerActor_la5fdcc;

// The trigger component an actor has at +0x1e8, as read here.
struct UnkTriggerState_la5fdcc {
    u8 pad_0x0[0x238];
    bool active;  // 0x238
    u8 pad_0x239[5];
    u8 flags;  // 0x23e
};

struct UnkTriggerNode_la5fdcc {
    UnkTriggerActor_la5fdcc* actor;
    UnkTriggerNode_la5fdcc* next;
};

struct UnkTriggerActor_la5fdcc {
    u8 pad_0x0[0x1e8];
    UnkTriggerState_la5fdcc* trigger;  // 0x1e8
    u8 pad_0x1f0[0x130];
    base::UnkLinkedList<UnkTriggerNode_la5fdcc> triggers;  // 0x320
};
static_assert(__builtin_offsetof(UnkTriggerActor_la5fdcc, triggers) == 0x320, "layout");

struct UnkTriggerInfo_la5fdcc {
    u32 field_0x0;
    u32 field_0x4;
    u32 field_0x8;
};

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
struct UnkTriggerRecord_la5fdcc : UnkTriggerWeakRecord_ovb0067 {
    ~UnkTriggerRecord_la5fdcc() {
        if (WeakHandle* h = handle) {
            if (--h->ref_count == 0)
                h->vf_0x10();
        }
    }

    UnkTriggerActor_la5fdcc* Actor() const {
        return reinterpret_cast<UnkTriggerActor_la5fdcc*>(handle ? handle->target : nullptr);
    }
    const UnkTriggerInfo_la5fdcc* Info() const {
        return reinterpret_cast<const UnkTriggerInfo_la5fdcc*>(&field_0x8);
    }
};

#pragma pack(push, 4)
// The inline array of records: its count and its storage.
struct UnkTriggerRecords_la5fdcc {
    u32 count;
    UnkTriggerRecord_la5fdcc data[16];  // 0x4

    void Resize(u32 n) {
        if (n < count) {
            for (u64 i = n; i < count; ++i)
                data[i].~UnkTriggerRecord_la5fdcc();
        } else {
            for (u64 i = count; i < n; ++i)
                new (&data[i]) UnkTriggerRecord_la5fdcc();
        }
        count = n;
    }

    // Removes `pos`, moving the last record into its place; returns where the next one is.
    UnkTriggerRecord_la5fdcc* Erase(UnkTriggerRecord_la5fdcc* pos) {
        UnkTriggerRecord_la5fdcc* last = data + count - 1;
        if (last != pos)
            *pos = *last;
        Resize(count - 1);
        return pos;
    }
};
#pragma pack(pop)
static_assert(sizeof(UnkTriggerRecords_la5fdcc) == 0x184, "layout");

struct UnkTriggerComponent_la5fdcc;

struct UnkTriggerComponentVtbl_la5fdcc {
    void* pad_0x0[0x188 / 8];
    void (*vf_0x188)(UnkTriggerComponent_la5fdcc* self, UnkTriggerActor_la5fdcc* actor,
                     const UnkTriggerInfo_la5fdcc* info);
    void* pad_0x190[2];
    void (*vf_0x1a0)(UnkTriggerComponent_la5fdcc* self, UnkTriggerActor_la5fdcc* actor,
                     const UnkTriggerInfo_la5fdcc* info);
};

struct UnkTriggerComponent_la5fdcc {
    UnkTriggerComponentVtbl_la5fdcc* vtable;
    u8 pad_0x8[0x28];
    UnkTriggerActor_la5fdcc* owner;  // 0x30
    u8 pad_0x38[0x28];
    UnkTriggerRecords_la5fdcc records;  // 0x60
    u8 pad_0x1e4[4];
    CStrId player_name;  // 0x1e8

    void vf_0x188(UnkTriggerActor_la5fdcc* actor, const UnkTriggerInfo_la5fdcc* info) {
        vtable->vf_0x188(this, actor, info);
    }
    void vf_0x1a0(UnkTriggerActor_la5fdcc* actor, const UnkTriggerInfo_la5fdcc* info) {
        vtable->vf_0x1a0(this, actor, info);
    }
};
static_assert(__builtin_offsetof(UnkTriggerComponent_la5fdcc, player_name) == 0x1e8, "layout");

static inline UnkTriggerActor_la5fdcc* Player() {
    return reinterpret_cast<UnkTriggerActor_la5fdcc*>(fn_7100dec788(g_unk_7101d47310));
}

static inline bool IsPlayer(const UnkTriggerActor_la5fdcc* actor) {
    return fn_7100dec788(g_unk_7101d47310) == reinterpret_cast<const UnkPlayer*>(actor);
}

// Whether the player is still allowed after one more trigger: an active one must have a flag of 0x12.
static inline bool StaysAllowed(bool allowed, const UnkTriggerState_la5fdcc* state) {
    if (!allowed || (state->active && !(state->flags & 0x12)))
        return false;
    return true;
}

// The game manager's part at +0x38 that the player's trigger state goes to.
static inline char* TriggerState() {
    return reinterpret_cast<char*>(g_unk_7101d47310->field_0x38);
}

void fn_7100a5fdcc(UnkTrigger_b50a5* trigger, UnkTriggerEntry_b50a5** __attribute__((noescape)) entry) {
    UnkTriggerComponent_la5fdcc* self = reinterpret_cast<UnkTriggerComponent_la5fdcc*>(trigger);
    UnkTriggerRecord_la5fdcc** it = reinterpret_cast<UnkTriggerRecord_la5fdcc**>(entry);

    UnkTriggerActor_la5fdcc* actor = (*it)->Actor();
    if (actor == Player())
        self->player_name = g_empty_str_id;

    *it = self->records.Erase(*it);
    self->vf_0x188(actor, (*it)->Info());

    UnkTriggerNode_la5fdcc* node = actor->triggers.head;
    while (node && node->actor != self->owner)
        node = node->next;
    if (node)
        actor->triggers.Remove(node);

    if (IsPlayer(actor)) {
        bool active = false;
        bool allowed = true;
        for (UnkTriggerNode_la5fdcc* n = actor->triggers.head; n; n = n->next) {
            UnkTriggerState_la5fdcc* state = n->actor->trigger;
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
