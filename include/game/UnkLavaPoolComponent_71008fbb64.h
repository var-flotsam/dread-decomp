#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "types.h"

class CCharClassLavaPoolComponent;

struct Unk2_71008fbb64 {
    void* field_0x0;  // 0x0
};

struct Unk0_71008fbb64 {
    bool field_0x0;  // 0x0
    bool field_0x1;  // 0x1
};

struct UnkLavaPoolComponent_71008fbb64 {
    void** field_0x0;                    // 0x0 (the vtable)
    u8 pad_0x8[0xad4];
    u32 field_0xadc;                     // 0xadc
    u8 pad_0xae0[1];
    bool field_0xae1;                    // 0xae1
    u8 pad_0xae2[7];
    bool field_0xae9;                    // 0xae9
    u8 pad_0xaea[0x8a];
    u32 field_0xb74;                     // 0xb74
    base::global::CStrId field_0xb78;  // 0xb78
    u8 pad_0xb80[0x40];
    u32 field_0xbc0;                     // 0xbc0
    f32 field_0xbc4[5];                  // 0xbc4
    u8 pad_0xbd8[8];
    bool field_0xbe0;                    // 0xbe0
    u8 pad_0xbe1[0xaf];
    f32 field_0xc90[5];                  // 0xc90
    u8 pad_0xca4[4];
    CCharClassLavaPoolComponent* field_0xca8;  // 0xca8
    bool field_0xcb0;                    // 0xcb0
    Unk0_71008fbb64 field_0xcb1;  // 0xcb1
    u8 pad_0xcb3[1];
    u32 field_0xcb4;                     // 0xcb4
    u8 pad_0xcb8[4];
    float field_0xcbc;                   // 0xcbc
    u8 pad_0xcc0[8];
    Unk2_71008fbb64 field_0xcc8;       // 0xcc8
};
static_assert(__builtin_offsetof(UnkLavaPoolComponent_71008fbb64, field_0xc90) == 0xc90, "layout");
static_assert(__builtin_offsetof(UnkLavaPoolComponent_71008fbb64, field_0xcc8) == 0xcc8, "layout");
