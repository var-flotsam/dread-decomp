#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

// A small record in the event-source objects of units 1449 to 1454; the vtable it is destroyed with is the
// caller's.
struct UnkVtableRecord_0x28 {
    void* vtable;
    u8 pad_0x8[0x8];
    void* field_0x10;
    void* field_0x18;
    u32 field_0x20;

    void Destroy(void** vt) {
        vtable = vt + 2;
        field_0x10 = nullptr;
        field_0x18 = nullptr;
        field_0x20 = 0;
    }
};
static_assert(sizeof(UnkVtableRecord_0x28) == 0x28, "UnkVtableRecord_0x28 layout");
