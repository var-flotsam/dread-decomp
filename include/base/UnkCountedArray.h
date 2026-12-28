#pragma once

// A fixed-capacity array stored in place: a u32 count with the raw storage of the elements behind it (4-byte
// aligned, whatever the element's own alignment is). The elements are only reached through the storage, which is
// what the original's loops show: they scale the count to bytes, test the byte count for zero and count it down,
// where an array member of the element type has its count tested instead.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

namespace base {

template <class T, u32 Capacity>
struct UnkCountedArray {
    u32 count;
    u8 storage[Capacity * sizeof(T)];

    T* begin() { return reinterpret_cast<T*>(storage); }
    T* end() { return begin() + count; }
};

// Whether the storage of a counted array of pointers to states holds one with the given id, and its slot.
template <class State>
static inline bool FindStateSlot(u8* storage, u32 count, s32 id, State**& slot) {
    for (State **it = reinterpret_cast<State**>(storage), **end = reinterpret_cast<State**>(storage) + count;
         it != end; ++it) {
        if (static_cast<s32>((*it)->id) == id) {
            slot = it;
            return true;
        }
    }
    return false;
}

// The first state with the given id, or null: the search every copy of the engine's state machine makes.
template <class State, u32 Capacity>
static inline State* FindState(UnkCountedArray<State*, Capacity>& states, s32 id) {
    State** slot;
    return FindStateSlot(states.storage, states.count, id, slot) ? *slot : nullptr;
}

}  // namespace base
