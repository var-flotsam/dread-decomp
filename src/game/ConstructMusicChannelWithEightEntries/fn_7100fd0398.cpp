// Unit 2635: per-frame update of a music-state holder: in the "INGAME" gui, counts a delay down to a
// requested state, then applies pending state requests and runs the current state, at most ten times.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkUpdatedStateMachine.h"
#include "base/global/CRntString.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU2553.h"
#include "types.h"

using base::global::CRntString;

struct UnkMusicStates_lfd0398 : base::UnkUpdatedStateMachine<base::UnkUpdatedState, 7, 0x7fffffff> {
    void Request(u32 id) {
        pending = id;
        if (id <= 7 && !busy)
            ApplyPending();
    }
};

struct UnkGui_lfd0398 {
    u8 pad_0x0[0x260];
    u32 field_0x260;
};

struct UnkMusicState_lfd0398 {
    u8 pad_0x0[0x30];
    UnkMusicStates_lfd0398 machine;  // 0x30
    u8 pad_0xe0[0xb68 - 0x30 - sizeof(UnkMusicStates_lfd0398)];
    u32 delayed_state;  // 0xb68
    f32 delay;          // 0xb6c
    f32 timer;          // 0xb70
};
static_assert(__builtin_offsetof(UnkMusicState_lfd0398, delayed_state) == 0xb68, "layout");

// CLEANUP(steering): branch hint: the order of two blocks in the loop's copy of SwitchState
void fn_7100fd0398(UnkMusicState_lfd0398* self, f32 dt) {
    UnkGui_lfd0398* gui =
        reinterpret_cast<UnkGui_lfd0398*>(fn_7100deab70(g_unk_7101d47310, CRntString("INGAME")));
    if (gui->field_0x260 == 0 && self->timer >= 0.0f && self->delay >= 0.0f && self->delayed_state != 0) {
        const u32 id = self->delayed_state;
        self->timer += dt;
        if (self->timer >= self->delay)
            self->machine.Request(id);
    }

    self->machine.busy = true;
    self->machine.ApplyPending();
    u32 repeats = 0;
    while (self->machine.current && self->machine.UpdateCurrent(dt)) {
        // The hint only moves the two blocks.
        if (__builtin_expect(repeats++ > UnkMusicStates_lfd0398::kLastRepeat, 0))
            break;
    }
    self->machine.busy = false;
}
