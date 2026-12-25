#pragma once

// CollisionHit (inferred name; no reflection type, RTTI or string names it): the 0x48-byte record of one
// collision query's hit. CMovementComponent holds two (floor and last_valid_floor). Its constructor is
// inlined where it is built: CMovementComponent's constructor (fn_71010d0754, and refl_Construct,
// fn_71010d482c) zeroes both references and every word after the id, and sets the id to -1, as the probe
// fn_71010d0fc8 does for the hit it passes to the query fn_7100d5b714. Its references are counted:
// CMovementComponent's destructor (fn_71010d092c) drops both of each hit, and a copy (fn_71010d0fc8) takes
// them through fn_71002a5d1c, which points the slot at the weak handle of what the source's handle points
// to. Where a member's name rests on more than those functions, the comment says what.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "types.h"

struct WeakHandle;

struct CollisionHit {
    // 0x0: what was hit, through its weak handle. fn_71010d1204 reads the target's +0x158, an object whose
    // virtual slot 3 gives a type (with type 2 it takes the floor as level).
    WeakHandle* object;
    WeakHandle* field_0x8;
    // 0x10: -1 when constructed. fn_71010d1ca4 resolves it as a handle in the pool at +0xa8 of what
    // object's target holds at +0x158 when that has type 16.
    s32 field_0x10 = -1;
    // 0x14: where the hit is. The probe fn_71010d0fc8 returns it, its y raised by the float at +0x60 of the
    // owner's +0x228.
    base::math::CVector3D point;
    // 0x20: CMovementComponent's fn_71010d2118 reads the floor's, negated, when the owner is not in the air
    // and the floor's object has a target.
    base::math::CVector3D field_0x20;
    // 0x2c: the surface's normal. fn_71010d1204 takes the floor's slope from its angle with straight up.
    base::math::CVector3D normal;
    u32 field_0x38;
    // 0x3c: fn_71010d1414 sets it from a zero-initialised local static when it clears the floor.
    u32 field_0x3c;
    u32 field_0x40;
};
static_assert(sizeof(CollisionHit) == 0x48, "CollisionHit layout");
