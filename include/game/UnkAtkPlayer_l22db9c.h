#pragma once

// nn::atk unit: a player as the functions that apply its output parameters see it.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkAtkVoice_l22db9c;

struct UnkAtkOutput_l22db9c {
    virtual void vf_0x0();
    virtual s32 GetBusCount();
    virtual s32 GetChannelCount();
};

struct UnkAtkPlayer_l22db9c {
    u8 pad_0x0[0x1e8];
    u16 dirty;
    u8 pad_0x1ea[0x76];
    UnkAtkVoice_l22db9c* voice;
    u8 pad_0x268[0x18];
    UnkAtkOutput_l22db9c* output;
};
static_assert(__builtin_offsetof(UnkAtkPlayer_l22db9c, voice) == 0x260, "voice offset");
static_assert(__builtin_offsetof(UnkAtkPlayer_l22db9c, output) == 0x280, "output offset");
