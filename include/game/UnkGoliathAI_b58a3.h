#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/CType.h"
#include "types.h"

// Another view of CGoliathAIComponent (reflected/CGoliathAIComponent.h).
struct UnkGoliathAI_b58a3 {
    void** vtable;
    u8 pad_0x8[0x14a28 - 0x8];
    f32 field_0x14a28;

    const base::reflection::CType* vf_0x0() {
        return reinterpret_cast<const base::reflection::CType* (*)(UnkGoliathAI_b58a3*)>(vtable[0])(this);
    }
};
