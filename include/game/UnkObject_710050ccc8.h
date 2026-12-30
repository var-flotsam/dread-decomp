#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/CClass.h"
#include "types.h"

struct UnkBlock_710050ccc8 {
    u8 pad_0x0[0x120];
    f32 field_0x120;
};

struct UnkObject_710050ccc8 {
    void** vtable;
    const base::reflection::CClass* vf_0x0() {
        return reinterpret_cast<const base::reflection::CClass* (*)(UnkObject_710050ccc8*)>(vtable[0])(this);
    }
    UnkBlock_710050ccc8* vf_0xd8() {
        return reinterpret_cast<UnkBlock_710050ccc8* (*)(UnkObject_710050ccc8*)>(vtable[27])(this);
    }
};
