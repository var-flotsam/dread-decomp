// Unit 437 (CAimComponent): picks the next aim state and, when it differs from the current one, asks the aim's
// state machine for it. A move to state 3 picks once more, forced; a further move releases the gun and the aimed
// object first. Returns whether a new state was asked for.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkUpdatedStateMachine.h"
#include "game/CGunComponent.h"
#include "game/UnkActor.h"
#include "game/UnkTU437.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

static const u32 kNoState = 5;

struct UnkAimStates_l347540 : base::UnkUpdatedStateMachine<base::UnkUpdatedState, 4, kNoState> {
    u32 CurrentId() const { return current ? current->id : kNoState; }

    // Asks for state `id`, which is switched to now unless the machine is busy.
    void Request(u32 id) {
        pending = id;
        if (!busy)
            ApplyPending();
    }

    static bool MustWait(bool valid, bool updating) { return !valid || updating; }

    // The same, testing the id together with the busy flag.
    void RequestChecked(u32 id) {
        pending = id;
        if (MustWait(id <= 4, busy))
            return;
        ApplyPending();
    }
};

struct UnkAimGun_l347540 {
    u8 pad_0x0[0x130];
    bool field_0x130;
};

struct UnkAim_l347540 {
    u8 pad_0x0[0x30];
    UnkActor* owner;  // 0x30
    u8 pad_0x38[0x8];
    UnkAimStates_l347540 states;  // 0x40
    u8 pad_0xf0[0x680 - 0xf0];
    WeakHandle* target;  // 0x680
};
static_assert(__builtin_offsetof(UnkAim_l347540, states) == 0x40, "layout");
static_assert(__builtin_offsetof(UnkAim_l347540, target) == 0x680, "layout");

// The state the aim should move to from `current`: 0 or 5 for none.
u32 fn_7100345820(UnkAim_l347540* self, u32 current, bool forced);

bool fn_7100347540(UnkAimUpdate_b49* aim_update) {
    auto* self = reinterpret_cast<UnkAim_l347540*>(aim_update);
    u32 next = fn_7100345820(self, self->states.CurrentId(), false);
    if (next == 0 || next == kNoState || next == self->states.CurrentId())
        return false;
    self->states.Request(next);
    if (next == 3) {
        u32 forced = fn_7100345820(self, 3, true);
        if (forced != 0 && forced != kNoState && forced != self->states.CurrentId()) {
            if (self->owner->field_0x2a8) {
                fn_710083ec2c(static_cast<UnkAimGun_l347540*>(self->owner->field_0x2a8));
                static_cast<UnkAimGun_l347540*>(self->owner->field_0x2a8)->field_0x130 = false;
            }
            ResetRef(&self->target);
            self->states.RequestChecked(forced);
        }
    }
    return true;
}
