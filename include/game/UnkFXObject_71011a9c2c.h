#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/color/CColor4F.h"
#include "base/math/CVector.h"
#include "types.h"

struct UnkFXObject_71011a9c2c;

struct UnkFXObjectVtable_71011a9c2c {
    void* unk_0x0[4];
    void (*vf_0x20)(UnkFXObject_71011a9c2c* self, const base::math::CVector3D& value);
    void* unk_0x28[3];
    void (*vf_0x40)(UnkFXObject_71011a9c2c* self, bool value);
    void* unk_0x48[9];
    void (*vf_0x90)(UnkFXObject_71011a9c2c* self, u32 value);
    void (*vf_0x98)(UnkFXObject_71011a9c2c* self, f32 value);
    void* unk_0xa0[15];
    void (*vf_0x118)(UnkFXObject_71011a9c2c* self);
    void* unk_0x120[4];
    void (*vf_0x140)(UnkFXObject_71011a9c2c* self, f32 value);
};
static_assert(__builtin_offsetof(UnkFXObjectVtable_71011a9c2c, vf_0x140) == 0x140, "vtable layout");

// What fn_71011a9c2c returns, as fn_710115439c, fn_7101153d78 and fn_7101154738 use it.
struct UnkFXObject_71011a9c2c {
    UnkFXObjectVtable_71011a9c2c* vtable;
    u32 field_0x8;
    u8 pad_0xc[0x1c];
    u8 field_0x28[0xf1];
    u8 field_0x119;
    u8 pad_0x11a[0x46];
    base::color::CColor4F color;  // 0x160
    u8 pad_0x170[0x3c];
    u8 field_0x1ac;

    u32 TopByte() const { return field_0x8 >> 24; }
};
static_assert(__builtin_offsetof(UnkFXObject_71011a9c2c, field_0x1ac) == 0x1ac, "UnkFXObject_71011a9c2c layout");
