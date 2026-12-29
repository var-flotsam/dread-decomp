#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/reflection/UnkReflValue.h"
#include "types.h"

// Three arrays and a flag (twice in the member at +0x48).
struct UnkSamusParamsArrays_l9b06dc {
    base::global::CRntVector<void*> lists[3];
    bool field_0x78;
};

struct UnkSamusParams_l9b06dc {
    void** vtable;
    u64 field_0x8;
    u32 field_0x10;
    base::reflection::UnkReflValue value;  // 0x18
    u8 pad_0x30[0x18];
    UnkSamusParamsArrays_l9b06dc arrays[2];  // 0x48
    f32 field_0x148;
    void* field_0x150;
    bool field_0x158;
    bool field_0x159;
    void* field_0x160;
    void* link_vtable;  // 0x168
    u64 field_0x170;
    u64 field_0x178;
    u64 field_0x180;
};
static_assert(__builtin_offsetof(UnkSamusParams_l9b06dc, arrays) == 0x48, "UnkSamusParams_l9b06dc layout");
static_assert(__builtin_offsetof(UnkSamusParams_l9b06dc, field_0x148) == 0x148, "UnkSamusParams_l9b06dc layout");
static_assert(__builtin_offsetof(UnkSamusParams_l9b06dc, field_0x180) == 0x180, "UnkSamusParams_l9b06dc layout");
