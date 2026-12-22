#pragma once

// A fixed-capacity array stored in place: a u32 count with the raw storage of the elements behind it (4-byte
// aligned, whatever the element's own alignment is). The elements are only reached through the storage, which is
// what the original's loops show: they scale the count to bytes, test the byte count for zero and count it down,
// where an array member of the element type has its count tested instead. Names are placeholders.
#include "types.h"

namespace base {

template <class T, u32 Capacity>
struct UnkCountedArray {
    u32 count;
    u8 storage[Capacity * sizeof(T)];

    T* begin() { return reinterpret_cast<T*>(storage); }
    T* end() { return begin() + count; }
};

// The slot of the first state of the given kind in an array of pointers to states, or null.
template <class State, u32 Capacity>
static inline State** FindStateSlot(UnkCountedArray<State*, Capacity>& states, s32 kind) {
    for (State **it = states.begin(), **end = states.end(); it != end; ++it) {
        if ((*it)->kind == kind)
            return it;
    }
    return nullptr;
}

// The first state of the given kind, or null.
template <class State, u32 Capacity>
static inline State* FindState(UnkCountedArray<State*, Capacity>& states, s32 kind) {
    State** slot = FindStateSlot(states, kind);
    return slot ? *slot : nullptr;
}

}  // namespace base
