#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Vector3.h"
#include "types.h"

// The object at +0x218 of an actor: fn_71006dd8a4 and fn_71006dd640 read the vector at +0x70 and the one vtable slot
// 0x280 returns (UnkFacingSource in game/UnkFacingSource.h is another view of an actor's +0x218).
struct UnkObject_71006dd8a4 {
    void** vtable;
    u8 pad_0x8[0x68];
    u8 field_0x70[0xc];

    base::math::Vector3 vf_0x280() {
        return reinterpret_cast<base::math::Vector3 (*)(UnkObject_71006dd8a4*)>(vtable[0x280 / 8])(this);
    }
};
