#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "types.h"

// querysystem::CFilter, the filters' base (constructor fn_71002bedc8, which clears the flag at +0x10).
struct UnkQueryParam {
    void** vtable;
    base::global::CStrId field_0x8;
    bool field_0x10;  // cleared by the constructor: a one-byte store at +0x10
    u8 pad_0x11[0x3];
    u32 field_0x14;
    u32 field_0x18;
    u32 field_0x1c;
    f32 field_0x20;
    f32 field_0x24;
};
