#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Vector3.h"
#include "game/UnkHitRef_l64b884.h"
#include "types.h"

// A collision hit (0x48 bytes): two references, a word, the point, two vectors, the fraction of the segment or sweep
// travelled and two words. It is at +0x8 of queries whose destructor leaves the vtable g_unk_7101a20ed8.
// CollisionHit (game/CollisionHit.h) is another view of one, and so are the other 0x48-byte hits of include/game, such
// as UnkCollisionHit48 (game/UnkCollisionHit48.h) and UnkPlasmaHit_l6b5c00 (game/UnkPlasmaHit_l6b5c00.h).
struct UnkCollisionHit_7101a20ed8 {
    UnkHitRef_l64b884 field_0x0;
    UnkHitRef_l64b884 field_0x8;
    s32 field_0x10;
    base::math::Vector3 point;
    base::math::Vector3 field_0x20;
    base::math::Vector3 field_0x2c;
    f32 fraction;
    u32 field_0x3c;
    u32 field_0x40;

    UnkCollisionHit_7101a20ed8()
        : field_0x10(-1), point(0.0f, 0.0f, 0.0f), field_0x20(0.0f, 0.0f, 0.0f), field_0x2c(0.0f, 0.0f, 0.0f),
          fraction(0), field_0x3c(0), field_0x40(0) {}
};
static_assert(sizeof(UnkCollisionHit_7101a20ed8) == 0x48, "UnkCollisionHit_7101a20ed8 layout");
