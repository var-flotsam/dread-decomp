#pragma once

// WeakHandleRef (inferred name; no reflection type, RTTI or string names it): a counted reference to an object's
// weak handle, held by value. A copy starts null and takes the source's handle, counting it, only when there is
// one (the copy constructor of CScorpiusMovingPoisonousGasAttack, fn_7100688f90, has it inline). What drops the
// count when the owner goes is not part of this type here: the owners' destructors do it.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct WeakHandle;

class WeakHandleRef {
public:
    WeakHandleRef() = default;
    // Defined in game/WeakHandleRefCopy.h, for the sources that copy one.
    WeakHandleRef(const WeakHandleRef& other);
    WeakHandleRef& operator=(const WeakHandleRef& other);

    WeakHandle* handle = nullptr;
};
static_assert(sizeof(WeakHandleRef) == 0x8, "WeakHandleRef layout");
