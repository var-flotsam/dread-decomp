#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkIdentity44_196_b68a1 {
    f32 m[16];

    UnkIdentity44_196_b68a1() : m{} {
        m[15] = 1.0f;
        m[10] = 1.0f;
        m[5] = 1.0f;
        m[0] = 1.0f;
    }
};

struct UnkObject196_b68a1 {
    void* vtable;
    u8 base_0x8[0x18];
    UnkIdentity44_196_b68a1 m0;  // 0x20
    UnkIdentity44_196_b68a1 m1;  // 0x60
    u64 field_0xa0;
    u32 field_0xa8;
    f32 scale;          // 0xac
    bool field_0xb0;
};
static_assert(__builtin_offsetof(UnkObject196_b68a1, field_0xb0) == 0xb0, "layout");
