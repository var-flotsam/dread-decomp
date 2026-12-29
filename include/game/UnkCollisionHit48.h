#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "game/UnkBallHitRef_l5cf2e8.h"
#include "types.h"

// A collision hit (0x48 bytes): the object hit and a second reference, an id, the point, two
// vectors and flags. game/CollisionHit.h is the same record without the counted references' release, and
// game/UnkBallHit_l5cf2e8.h has another vector type.
struct UnkCollisionHit48 {
    UnkBallHitRef_l5cf2e8 object;
    UnkBallHitRef_l5cf2e8 field_0x8;
    s32 id;
    base::math::CVector3D point;
    base::math::CVector3D field_0x20;
    base::math::CVector3D normal;
    u32 field_0x38;
    u32 flags;
    u32 field_0x40;

    UnkCollisionHit48()
        : id(-1), point{0.0f, 0.0f, 0.0f}, field_0x20{0.0f, 0.0f, 0.0f}, normal{0.0f, 0.0f, 0.0f}, field_0x38(0),
          flags(0), field_0x40(0) {}
};
static_assert(sizeof(UnkCollisionHit48) == 0x48, "UnkCollisionHit48 layout");
