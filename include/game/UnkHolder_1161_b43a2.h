#pragma once

// The entry of unit 1161 as its destructors see it.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "types.h"

struct UnkMember_e8_b42;

struct UnkHolder_1161_b43a2 {
    void** vtable;
    u8 pad_0x8[0xb0];
    base::global::CRntVector<void*> items;  // 0xb8
    u8 pad_0xe0[0x8];
    u8 field_0xe8[0x60];
    UnkMember_e8_b42* member() { return reinterpret_cast<UnkMember_e8_b42*>(field_0xe8); }
};

static_assert(sizeof(UnkHolder_1161_b43a2) == 0x148, "UnkHolder_1161_b43a2 size");
