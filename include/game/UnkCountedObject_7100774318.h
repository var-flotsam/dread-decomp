#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <atomic>

#include "base/RefCounted.h"
#include "types.h"

// A base::RefCounted with a pointer at +0x10, loaded again at each read (game_s2/WeakHandle.h's WeakHandle has the
// same layout).
template <class T>
struct UnkCountedObject_7100774318 : base::RefCounted {
    std::atomic<T*> field_0x10;
    T* Get() const { return field_0x10.load(std::memory_order_relaxed); }
};
