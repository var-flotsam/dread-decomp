#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/snd/UnkSoundSystemATK.h"
#include "types.h"

struct UnkRampTable {
    u8 pad_0x000[0x194];
    f32 start[8];
    f32 slope[8];
    f32 target[8];
    u8 pad_0x1f4[0x347 - 0x1f4];
    bool dirty;
};

struct UnkSoundMgr {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28(f32 dt);

    base::snd::UnkSoundSystemATK field_0x8;
    u8 pad_0x400550[0x400910 - 0x400550];
    bool field_0x400910[8];
    u8 pad_0x400918[0x28];
};
static_assert(sizeof(UnkSoundMgr) == 0x400940, "UnkSoundMgr layout");
