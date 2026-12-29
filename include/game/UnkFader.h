#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkFaderModel {
    u8 pad_0x0[0x80];
    u8 target[1];  // 0x80
};

struct UnkFader {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual void vf_0x38();
    virtual void vf_0x40();
    virtual void vf_0x48();
    virtual void vf_0x50(bool flag);
    u8 pad_0x8[0xd8];
    f32 time_limit;  // 0xe0
    u8 pad_0xe4[0x15];
    bool active;  // 0xf9
    u8 pad_0xfa[0xe];
    UnkFaderModel* model;  // 0x108
    f32 timer_a;  // 0x110
    f32 duration;  // 0x114
    f32 timer_b;  // 0x118
    f32 level_from;  // 0x11c
    f32 level_to;  // 0x120
    f32 timer_c;  // 0x124
    bool restart_b;  // 0x128
    bool arg_c;  // 0x129
    bool scaled;  // 0x12a
    u8 pad_0x12b;
    bool timer_a_running;  // 0x12c
};
static_assert(__builtin_offsetof(UnkFader, timer_a_running) == 0x12c, "layout");
