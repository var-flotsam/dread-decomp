#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "types.h"

struct UnkNavPath_b66a4 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual bool vf_0x20();
};

struct UnkNavKind1_b66a4 {
    u8 pad_0x0[0x12bf8];
    UnkNavPath_b66a4 field_0x12bf8;
    u8 pad_0x12c00[0x3810c - 0x12c00];
    base::math::CVector3D field_0x3810c;
};

struct UnkNavKind7_b66a4 {
    u8 pad_0x0[0x12c08];
    UnkNavPath_b66a4 field_0x12c08;
    u8 pad_0x12c10[0x3811c - 0x12c10];
    base::math::CVector3D field_0x3811c;
};

static_assert(__builtin_offsetof(UnkNavKind1_b66a4, field_0x3810c) == 0x3810c, "layout");
static_assert(__builtin_offsetof(UnkNavKind7_b66a4, field_0x3811c) == 0x3811c, "layout");
