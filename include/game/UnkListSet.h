#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "types.h"

// Three lists; the first holds the addresses of slots that refer back to this set.
struct UnkListSet {
    base::global::CRntVector<void**> slots;
    base::global::CRntVector<void*> field_0x28;
    base::global::CRntVector<void*> field_0x50;
    u8 pad_0x78[0x8];

    void Release() {
        void*** end = slots.data + slots.count;
        for (void*** it = slots.data; it != end; ++it)
            **it = nullptr;
        slots.Clear();
        field_0x28.Clear();
        field_0x50.Clear();
        field_0x50.Free();
        field_0x28.Free();
        slots.Free();
    }
};
static_assert(sizeof(UnkListSet) == 0x80, "UnkListSet layout");
