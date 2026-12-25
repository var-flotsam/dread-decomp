#pragma once

// The search every copy of the engine's state machine makes for a state by id: the states sit in a fixed array
// of pointers after a u32 count, and the original walks them with a byte count it tests after the shift,
// stepping the pointer before the count. Only files under drafts/ still use this one: a source keeps its states
// in a base::UnkCountedArray and calls base::FindState (base/UnkCountedArray.h), which needs no barrier.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

template <class StatePtr, class Id>
static inline StatePtr FindStateById(StatePtr* p, u32 count, Id id) {
    u64 size = (u64)count * sizeof(StatePtr);
    // The original tests the byte count, not the count, for zero (the barrier keeps the shift).
    asm("" : "+r"(size));
    for (; size != 0; ++p, size -= sizeof(StatePtr)) {
        if ((*p)->id == id)
            return *p;
    }
    return nullptr;
}
