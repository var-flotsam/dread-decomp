#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

// The shape fn_7100d618f8 (game/logic/collision/CCircleShape2D.h) takes. UnkLavaDropsShape_A2_b71
// (game/UnkLavaDropsShape_A2_b71.h), UnkCircleShape_7100d616fc (game/logic/collision/UnkCircleShape_7100d616fc.h)
// and UnkCircleShape_7100d61664 (game/logic/collision/UnkCircleShape_7100d61664.h) are other views of a
// CCircleShape2D; UnkShape_ee29a0 (game/logic/collision/UnkPolygonShape_ee29a0.h), UnkColliderShape_b46a3
// (game/logic/collision/UnkColliderShape_b46a3.h), UnkWaterShape_laa6a2c (game/UnkWaterShape_laa6a2c.h),
// UnkShape_l2a3088 (game/UnkTU365_EdgePairs.h), UnkShape_71004c19d0 (game/UnkOBoxShape_71004c19d0.h) and
// UnkCollisionShape_71009e4988 (game/logic/collision/UnkCollisionShape_71009e4988.h) are views of a shape at +0x158
// of a collider.
struct UnkSphereShape_ovb0135 {
    void** vtable;
    s32 vf_0x18() { return reinterpret_cast<s32 (*)(UnkSphereShape_ovb0135*)>(vtable[0x18 / 8])(this); }
    void vf_0x78() { reinterpret_cast<void (*)(UnkSphereShape_ovb0135*)>(vtable[0x78 / 8])(this); }
};
