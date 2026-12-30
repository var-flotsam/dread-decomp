#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Vector3.h"
#include "game/UnkActor.h"
#include "types.h"

// The x and y of the translation of an actor's transform, copied word by word as base::math::Vector3 copies.
struct UnkActorXY_71010d313c {
    f32 x, y;
    explicit UnkActorXY_71010d313c(const UnkActor* a) {
        ((a_u32*)this)[0] = ((const a_u32*)&a->field_0x44)[0];
        ((a_u32*)this)[1] = ((const a_u32*)&a->field_0x54)[0];
    }
};
