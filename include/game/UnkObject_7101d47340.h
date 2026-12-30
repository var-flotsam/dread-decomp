#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

// What g_unk_7101d47340's +0x0 points to: UnkObject_7100dd8540 (game/UnkObject_7100dd8540.h) up to slot 0x30, with
// that slot's arguments and result.
struct UnkObject_7101d47340 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual bool vf_0x30(u32 a, u32 b);
};
