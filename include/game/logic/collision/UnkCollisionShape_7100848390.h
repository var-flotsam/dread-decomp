#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"

// A collision shape: fn_7100848390 and fn_7100848f74 test points with slot 0x50. UnkShape_7100e4466c
// (game/UnkShape_7100e4466c.h), what pLogicShape of a CLogicShapeComponent points to, is another view by the same slot;
// UnkObject_7101102f3c (game/UnkObject_7101102f3c.h) and UnkSwarmArea_b66a4 (game/UnkSwarmArea_b66a4.h) have the same
// slot 0x50. UnkCollisionShape_71009e4988 (game/logic/collision/UnkCollisionShape_71009e4988.h), UnkShape_ee29a0
// (game/logic/collision/UnkPolygonShape_ee29a0.h), UnkShape_71004c19d0 (game/UnkOBoxShape_71004c19d0.h),
// UnkSphereShape_ovb0135 (game/logic/collision/UnkSphereShape_ovb0135.h), UnkColliderShape_b46a3
// (game/logic/collision/UnkColliderShape_b46a3.h), UnkWaterShape_laa6a2c (game/UnkWaterShape_laa6a2c.h) and
// UnkShape_l2a3088 (game/UnkTU365_EdgePairs.h) are views of a shape with other slots.
struct UnkCollisionShape_7100848390 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual void vf_0x38();
    virtual void vf_0x40();
    virtual void vf_0x48();
    virtual bool vf_0x50(const base::math::CVector2D& point);
};
