#pragma once

// Pointers stored inside a resource block that is moved from one base address to another: each is found by
// its location and changed by the distance between the two bases. Used by the resource units 231 and 235.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

// Moves the pointer stored at a location by the distance from `from` to `to`; a null pointer stays null.
static inline void RebaseStoredPointer(u64 location, u8* from, u8* to) {
    u64& address = *reinterpret_cast<u64*>(location);
    const u64 value = address;
    if (from == to || value == 0)
        return;
    address = value + (to - from);
}

template <class T>
static inline void RebasePointer(T*& pointer, u8* from, u8* to) {
    RebaseStoredPointer(reinterpret_cast<u64>(&pointer), from, to);
}

// The same for a pointer read as one, not as an address: the compiler keeps the two reads apart.
template <class T>
static inline void MovePointer(T*& pointer, u8* from, u8* to) {
    T* const value = pointer;
    if (from == to || !value)
        return;
    pointer = reinterpret_cast<T*>(reinterpret_cast<u64>(value) + (to - from));
}

// Makes a track usable where the block is now (`current`), moves the pointer it holds at +0x18, then stores the
// track's address as it will be once the block is at `to`.
template <class T>
static inline void RelocateTrack(T*& track, u8* current, u8* from, u8* to) {
    RebasePointer(track, from, current);
    if (track)
        RebasePointer(track->field_0x18, from, to);
    MovePointer(track, current, to);
}
