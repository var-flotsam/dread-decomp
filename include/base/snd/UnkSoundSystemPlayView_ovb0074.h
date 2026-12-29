#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <nn/os.h>

#include "base/snd/UnkSoundSystemATK.h"
#include "types.h"

struct UnkSoundSystemPlayView_ovb0074 {
    void** vtable;
    base::snd::UnkSoundSystemATK member;  // 0x8
    u8 pad_member[0x4008f0 - 0x8 - sizeof(base::snd::UnkSoundSystemATK)];
    u32 limits[8];              // 0x4008f0
    bool enabled[8];            // 0x400910
    u8 pad_0x400918[8];
    nn::os::MutexType mutex;  // 0x400920
};
static_assert(__builtin_offsetof(UnkSoundSystemPlayView_ovb0074, mutex) == 0x400920, "layout");
