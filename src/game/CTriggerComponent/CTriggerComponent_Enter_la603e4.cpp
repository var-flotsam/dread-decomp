// CTriggerComponent's unit (tools/tu_map.py unit 1578): an actor enters the trigger; it is recorded and,
// for the player, the game manager learns what the triggers it is in say.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkLinkedList.h"
#include "base/global/CStrId.h"
#include "game/CPlayerInfo.h"
#include "game/UnkGameManager.h"
#include "game/UnkRefWordsPair_7100a4734c.h"
#include "game/UnkTU2523.h"
#include "game/UnkTU2553.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

#include <new>

using base::global::CStrId;

struct UnkTriggerActor_la603e4;

// The trigger component an actor has at +0x1e8, as read here.
struct UnkTriggerState_la603e4 {
    u8 pad_0x0[0x238];
    bool active;  // 0x238
    u8 pad_0x239[5];
    u8 flags;  // 0x23e

};

struct UnkTriggerNode_la603e4 {
    UnkTriggerActor_la603e4* actor;
    UnkTriggerNode_la603e4* next;

    explicit UnkTriggerNode_la603e4(UnkTriggerActor_la603e4* a) : actor(a), next(nullptr) {}
};

struct UnkTriggerActor_la603e4 {
    u8 pad_0x0[0x30];
    CStrId name;  // 0x30
    u8 pad_0x38[0x1b0];
    UnkTriggerState_la603e4* trigger;  // 0x1e8
    u8 pad_0x1f0[0x130];
    base::UnkLinkedList<UnkTriggerNode_la603e4> triggers;  // 0x320
};
static_assert(__builtin_offsetof(UnkTriggerActor_la603e4, triggers) == 0x320, "layout");

struct UnkTriggerArg_la603e4 {
    UnkTriggerActor_la603e4* actor;
    UnkWords_7100a4734c info;  // 0x8
};

struct UnkTriggerComponent_la603e4;

struct UnkTriggerComponentVtbl_la603e4 {
    void* pad_0x0[0x180 / 8];
    void (*vf_0x180)(UnkTriggerComponent_la603e4* self, UnkTriggerActor_la603e4* actor,
                     UnkWords_7100a4734c* info);
};

struct UnkTriggerComponent_la603e4 {
    UnkTriggerComponentVtbl_la603e4* vtable;
    u8 pad_0x8[0x28];
    UnkTriggerActor_la603e4* owner;  // 0x30
    u8 pad_0x38[0x28];
    u32 count;  // 0x60
    u8 storage[16 * sizeof(UnkRefWordsPair_7100a4734c)];  // 0x64
    u8 pad_0x1e4[4];
    CStrId player_name;  // 0x1e8

    UnkRefWordsPair_7100a4734c* items() { return reinterpret_cast<UnkRefWordsPair_7100a4734c*>(storage); }
    void Add(const UnkRefPtr& ref, UnkWords_7100a4734c info) {
        new (&items()[count]) UnkRefWordsPair_7100a4734c(ref, info);
        ++count;
    }
    void vf_0x180(UnkTriggerActor_la603e4* actor, UnkWords_7100a4734c* info) {
        vtable->vf_0x180(this, actor, info);
    }
};
static_assert(__builtin_offsetof(UnkTriggerComponent_la603e4, player_name) == 0x1e8, "layout");

static inline UnkTriggerActor_la603e4* Player() {
    return reinterpret_cast<UnkTriggerActor_la603e4*>(fn_7100dec788(g_unk_7101d47310));
}

static inline bool IsPlayer(const UnkTriggerActor_la603e4* actor) {
    return fn_7100dec788(g_unk_7101d47310) == reinterpret_cast<const UnkPlayer*>(actor);
}

// Whether the player is still allowed after one more trigger: an active one must have a flag of 0x12.
static inline bool StaysAllowed(bool allowed, const UnkTriggerState_la603e4* state) {
    if (!allowed || (state->active && !(state->flags & 0x12)))
        return false;
    return true;
}

// The game manager's part at +0x38 that the player's trigger state goes to.
static inline char* TriggerState() {
    return reinterpret_cast<char*>(g_unk_7101d47310->field_0x38);
}

void fn_7100a603e4(UnkTriggerComponent_la603e4* self, UnkTriggerArg_la603e4* arg) {
    if (arg->actor == Player())
        self->player_name = arg->actor->name;
    UnkRefPtr ref = RefTo_7100a4734c(fn_7100d78378(reinterpret_cast<UnkWeakTarget*>(arg->actor)));
    self->Add(ref, arg->info);

    UnkTriggerActor_la603e4* actor = arg->actor;
    void* memory = actor->triggers.allocator->Allocate(sizeof(UnkTriggerNode_la603e4), 8,
                                                       actor->triggers.flags);
    if (memory)
        actor->triggers.PushBackTailFirst(new (memory) UnkTriggerNode_la603e4(self->owner));

    UnkTriggerActor_la603e4* entered = arg->actor;
    if (IsPlayer(entered)) {
        bool active = false;
        bool allowed = true;
        for (UnkTriggerNode_la603e4* n = entered->triggers.head; n; n = n->next) {
            UnkTriggerState_la603e4* state = n->actor->trigger;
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

    self->vf_0x180(arg->actor, &arg->info);
}
