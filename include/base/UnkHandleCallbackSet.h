#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/ErasedValueVector.h"
#include "base/CountedRef.h"

// Three values and a callback set whose owner is a handle assigned by fn_7100234f78.
struct UnkHandleCallbackSet {
    void* vtable;
    ErasedValueVector callbacks;
    u32 field_0x30;
    base::CountedRef owner;

    __attribute__((always_inline)) UnkHandleCallbackSet& operator=(const UnkHandleCallbackSet& other) {
        const base::CountedRef* from = &other.owner;
        fn_7100234f78(&owner, from);
        field_0x30 = other.field_0x30;
        fn_710023b29c(&callbacks, &other.callbacks);
        return *this;
    }
};
