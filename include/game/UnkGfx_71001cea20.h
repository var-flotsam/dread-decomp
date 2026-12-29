#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector4D.h"
#include "types.h"

struct UnkUniformTables;

struct UnkVectorElement_71001cea20 {
    u8 pad_0x0[0x8];
    base::math::CVector4D value;  // 0x8
};

struct UnkVectorMap_71001cea20 {
    UnkVectorElement_71001cea20* values;
    u64* keys;
    u32 count;

    UnkVectorElement_71001cea20* Find(u64 key) {
        u64 i = 0;
        while (i < count && keys[i] != key)
            i++;
        return &values[i];
    }
};

struct UnkCallbackObject_71001cea20 {
    u8 pad_0x0[0x40];
    void (*callback)(UnkCallbackObject_71001cea20* self);  // 0x40
};

// The graphics system (unit 259) as fn_71001cea20 and fn_71001ced1c read it.
struct UnkGfx_71001cea20 {
    u8 pad_0x0[0x8];
    UnkVectorElement_71001cea20* values;  // 0x8
    u64* keys;                          // 0x10
    u32 count;                          // 0x18
    u8 pad_0x1c[0x100160 - 0x1c];
    UnkCallbackObject_71001cea20* objects[0x2000];  // 0x100160
    u32 object_count;                               // 0x110160
    u8 pad_0x110164[0x317a998 - 0x110164];
    u32 pass;  // 0x317a998
    u8 pad_0x317a99c[0x317acc0 - 0x317a99c];
    u64 field_0x317acc0;
    u8 pad_0x317acc8[0x317af68 - 0x317acc8];
    UnkUniformTables* uniforms;  // 0x317af68
    void* program;               // 0x317af70
    u8 pad_0x317af78[0x317af7c - 0x317af78];
    u8 field_0x317af7c;
    u8 pad_0x317af7d[0x318366a - 0x317af7d];
    u16 field_0x318366a;
    u8 pad_0x318366c[0x318366d - 0x318366c];
    u8 field_0x318366d;
};
