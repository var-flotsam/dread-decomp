#pragma once

// The base of the music states the tunable music manager's state machines hold (0x30 bytes: a vtable, the
// machine that owns it, its id), and the registration function of the holder derived from it.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkMusicMachine_lfd4db8;

struct UnkMusicState_lfd4db8 {
    void** vtable;
    UnkMusicMachine_lfd4db8* machine;
    u32 id;
    u8 pad_0x14[0x30 - 0x14];

    void Enter(u32 previous_id) {
        reinterpret_cast<void (*)(UnkMusicState_lfd4db8*, u32)>(vtable[0x10 / 8])(this, previous_id);
    }
    void Leave(bool changing) {
        reinterpret_cast<void (*)(UnkMusicState_lfd4db8*, bool)>(vtable[0x18 / 8])(this, changing);
    }
};
static_assert(sizeof(UnkMusicState_lfd4db8) == 0x30, "layout");

void fn_7100fcfe14(UnkMusicState_lfd4db8* state);
