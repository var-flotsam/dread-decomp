#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkWaterShape_laa6a2c;

struct UnkWaterCollider_laa6a2c {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual void vf_0x38();
    virtual void vf_0x40();
    virtual void Refresh();  // 0x48
    u8 pad_0x8[0x150];
    UnkWaterShape_laa6a2c* shape;  // 0x158
};
static_assert(__builtin_offsetof(UnkWaterCollider_laa6a2c, shape) == 0x158, "layout");
