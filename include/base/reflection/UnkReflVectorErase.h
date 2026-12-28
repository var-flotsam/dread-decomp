#pragma once

// Erase slot (0x128) of the reflected 0x28-byte vectors of plain elements: a CRntVector followed by 0x18 bytes
// of its own (their type descriptions give the size).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.

#include "base/global/CRntVector.h"
#include "types.h"

namespace base {
namespace reflection {

template <class T>
struct UnkReflVector {
    global::CRntVector<T> items;
    u8 pad_0x10[0x18];
};

// The index an iterator starts with goes to a position counted from the collection's own address and back.
template <class T>
inline void UnkReflVectorErase(UnkReflVector<T>* self, const u32* it) {
    T* origin = reinterpret_cast<T*>(self);
    T* position = origin + *it;
    self->items.EraseAt((u32)(position - origin));
}

}  // namespace reflection
}  // namespace base
