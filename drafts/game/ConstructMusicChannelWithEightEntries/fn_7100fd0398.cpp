// Unit 2635: per-frame update of a music-state holder: in the "INGAME" gui, counts a delay down to a
// requested state, then applies pending state requests and runs the current state, at most ten times.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntString.h"
#include "game/UnkGameManager.h"
#include "game/UnkSmMachine_b61.h"
#include "game/UnkSmState_b61.h"
#include "game/UnkTU2553.h"
#include "base/UnkCountedArray.h"
#include "types.h"

using base::global::CRntString;

static inline bool FindState_b61(UnkSmMachine_b61* self, u32 id, UnkSmState_b61*& out) {
    out = base::FindState(self->states, id);
    return out != nullptr;
}

// Switches to state `id` (the b59 "apply pending" body) and clears the pending id.
template <u32 None>
static inline void SwitchState_b61(UnkSmMachine_b61* self, u32 id, UnkSmState_b61* current) {
    if (!current || current->id != id) {
        UnkSmState_b61* found;
        UnkSmState_b61* next;
        u32 enter;
        if (FindState_b61(self, id, found)) {
            next = found;
            enter = true;
        } else {
            if (id != 0)
                goto done;
            enter = false;
            next = nullptr;
        }
        if (current) {
            current->vf_0x18(id);
            self->vf_0x28(self->current, next);
        }
        self->previous = self->current;
        self->current = found;
        if (enter) {
            typedef void (*EnteredFn)(UnkSmState_b61*, s32);
            s32 previous_id = self->previous ? self->previous->id : None;
            EnteredFn entered = (*reinterpret_cast<EnteredFn**>(found))[2];
            entered(next, previous_id);
            self->vf_0x20(self->previous, next);
        }
    }
done:
    self->pending = None;
}

template <u32 Last, u32 None>
static inline void Apply_b61(UnkSmMachine_b61* self) {
    u32 id = self->pending;
    if (id > Last)
        return;
    SwitchState_b61<None>(self, id, self->current);
}

template <u32 Last, u32 None>
static inline void Update_b61(UnkSmMachine_b61* self, f32 dt) {
    self->busy = true;
    if (self->pending != None)
        Apply_b61<Last, None>(self);
    u32 i = 0;
    while (UnkSmState_b61* current = self->current) {
        current->vf_0x20(dt);
        if (self->pending == None)
            break;
        Apply_b61<Last, None>(self);
        if (i++ > 8)
            break;
    }
    self->busy = false;
}

template <u32 Last, u32 None>
static inline void Request_b61(UnkSmMachine_b61* self, u32 id) {
    self->pending = id;
    if (id > Last || self->busy)
        return;
    SwitchState_b61<None>(self, id, self->current);
}

struct UnkGui_lfd0398 {
    u8 pad_0x0[0x260];
    u32 field_0x260;
};

struct UnkMusicState_lfd0398 {
    u8 pad_0x0[0x30];
    UnkSmMachine_b61 machine;  // 0x30
    u8 pad_0xe0[0xb68 - 0xe0];
    u32 delayed_state;  // 0xb68
    f32 delay;          // 0xb6c
    f32 timer;          // 0xb70
};
static_assert(__builtin_offsetof(UnkMusicState_lfd0398, delayed_state) == 0xb68, "layout");

void fn_7100fd0398(UnkMusicState_lfd0398* self, f32 dt) {
    UnkGui_lfd0398* gui =
        reinterpret_cast<UnkGui_lfd0398*>(fn_7100deab70(g_unk_7101d47310, CRntString("INGAME")));
    if (gui->field_0x260 == 0 && self->timer >= 0.0f && self->delay >= 0.0f && self->delayed_state != 0) {
        u32 id = self->delayed_state;
        self->timer += dt;
        if (self->timer >= self->delay)
            Request_b61<7, 0x7fffffff>(&self->machine, id);
    }

    Update_b61<7, 0x7fffffff>(&self->machine, dt);
}
