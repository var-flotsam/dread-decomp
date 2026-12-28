#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/CClass.h"
#include "types.h"

struct UnkGrabAI {
    void** vtable;
    u8 pad_0x8[0x15a4];
    f32 field_0x15ac;

    const base::reflection::CType* vf_0x0() {
        return reinterpret_cast<const base::reflection::CType* (*)(UnkGrabAI*)>(vtable[0])(this);
    }
};
