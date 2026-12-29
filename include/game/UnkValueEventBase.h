#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/UnkReflCast.h"
#include "base/reflection/UnkReflValue.h"
#include "types.h"

// The common base of the event objects units 1449, 1452, 1454 and 1461 build or destroy: a vtable and a reflected
// value at +0x18 (0x30 bytes).
struct UnkValueEventBase {
    void* vtable;
    u8 pad_0x8[0x10];
    base::reflection::UnkReflValue field_0x18;

    void DestroyBase(void** vt) {
        vtable = vt + 2;
        fn_71000a1c60(&field_0x18);
    }
};
static_assert(sizeof(UnkValueEventBase) == 0x30, "UnkValueEventBase layout");
