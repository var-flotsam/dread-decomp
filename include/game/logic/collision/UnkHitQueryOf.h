#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/logic/collision/UnkColliderResult.h"
#include "types.h"

// The query as a polygon collection's tree walk sees it: the sink's third virtual takes the hit by reference.
template <class Hit>
struct UnkHitQueryOf {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual UnkColliderResult vf_0x10(const Hit& hit);
    u8 pad_0x8[0x10];
    const void* field_0x18;
    void* field_0x20;
};
