#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

// A reference-counted handle on a collider. `Collider` is each source's own view of one.
template <class Collider>
struct UnkColliderRefOf {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void Destroy();
    s32 ref_count;
    Collider* collider;  // 0x10
};
