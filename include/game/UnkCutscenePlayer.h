#pragma once

// The player a cutscene component runs (unit 2661).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/snd/SoundHandle.h"
#include "types.h"

struct UnkCutscenePlayer_b43a2 {
    u8 pad_0x0[0x300];
    base::snd::SoundHandle sound;  // 0x300
    u8 pad_0x310[0x1a0];
    s32 state;  // 0x4b0
    u8 pad_0x4b4[0xc];
    f32 timer;     // 0x4c0
    f32 duration;  // 0x4c4
    u8 pad_0x4c8[0x3c];
    u8 field_0x504;
};
static_assert(__builtin_offsetof(UnkCutscenePlayer_b43a2, field_0x504) == 0x504, "layout");

// Finishes the cutscene; the callers seen ignore the answer.
bool fn_7101069138(UnkCutscenePlayer_b43a2* self, bool flag);
