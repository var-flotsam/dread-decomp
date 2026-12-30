// Unit 1454: measures where the grapple's target stands relative to a position: the flat offset to it, its
// distance and direction, the facing projected on that direction and on its side, and which way to turn.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "game/UnkVec3fOps.h"
#include "types.h"

using base::math::Vector3;

struct UnkMove_b152;
f32 fn_71009e5114(UnkMove_b152* self);

// The measurements.
struct UnkAimParts_l9842e4 {
    base::math::Vector3 offset{0.0f, 0.0f, 0.0f};  // 0x0
    f32 distance = 0.0f;               // 0xc
    base::math::Vector3 dir{0.0f, 0.0f, 0.0f};     // 0x10
    base::math::Vector3 side{0.0f, 0.0f, 0.0f};    // 0x1c
    base::math::Vector3 facing{0.0f, 0.0f, 0.0f};  // 0x28
    f32 ahead = 0.0f;                  // 0x34
    f32 across = 0.0f;                 // 0x38
    base::math::Vector3 up{0.0f, 0.0f, 0.0f};      // 0x3c
    bool in_front = false;             // 0x48
    bool near = false;                 // 0x49
    f32 turn = 0.0f;                   // 0x4c
};
static_assert(sizeof(UnkAimParts_l9842e4) == 0x50, "layout");

// The tracked object: its virtual 0x188 gives a position.
struct UnkTargetVtable_l9842e4 {
    void* pad_0x0[0x188 / 8];
    Vector3 (*GetPosition)(struct UnkTarget_l9842e4* self);  // 0x188
};

struct UnkTarget_l9842e4 {
    UnkTargetVtable_l9842e4* vtable;
};

struct UnkOwner_l9842e4 {
    u8 pad_0x0[0x38];
    base::math::Matrix44 xform;  // 0x38
};

struct UnkActor_l9842e4 {
    u8 pad_0x0[0x30];
    UnkOwner_l9842e4* owner;  // 0x30
    u8 pad_0x38[0x1d8 - 0x38];
    Vector3 facing;  // 0x1d8
};

struct UnkInner_l9842e4 {
    u8 pad_0x0[0x38];
    UnkMove_b152* move;  // 0x38
};

struct UnkOuter_l9842e4 {
    u8 pad_0x0[0x8];
    UnkInner_l9842e4* inner;  // 0x8
};

struct UnkSelf_l9842e4 {
    u8 pad_0x0[0x8];
    UnkOuter_l9842e4* outer;  // 0x8
    u8 pad_0x10[0x3e4 - 0x10];
    f32 field_0x3e4;
};

UnkTarget_l9842e4* fn_710097f1c8(UnkSelf_l9842e4* self);
UnkActor_l9842e4* fn_710097f188(UnkSelf_l9842e4* self);

static inline f32 Sign(f32 v) { return (v > 0.0f) - (v < 0.0f); }

struct UnkGrapple_l983e00;
UnkAimParts_l9842e4 fn_71009842e4(UnkGrapple_l983e00* grapple, const Vector3& position, f32 stickX) {
    UnkSelf_l9842e4* self = reinterpret_cast<UnkSelf_l9842e4*>(grapple);
    UnkAimParts_l9842e4 aim;
    UnkTarget_l9842e4* target = fn_710097f1c8(self);
    UnkActor_l9842e4* actor = fn_710097f188(self);
    UnkOwner_l9842e4* owner = actor->owner;
    aim.facing = actor->facing;
    Vector3 pos = target->vtable->GetPosition(target);
    const f32 dx = pos.x - position.x;
    const f32 dy = pos.y - position.y;
    aim.offset.z = 0.0f;
    aim.offset.y = dy;
    aim.offset.x = dx;
    if (self->field_0x3e4 != 0.0f) {
        aim.up.x = self->field_0x3e4;
        aim.up.y = 0.0f;
        aim.up.z = 0.0f;
    } else {
        const base::math::Matrix44& m = fn_710002614c(&owner->xform);
        aim.up = Vector3(m.m[2], m.m[6], m.m[10]);
    }

    aim.distance = 0.0f;
    const f32 length_sq = LengthSq(aim.offset);
    if (length_sq > 1e-5f) {
        aim.distance = sqrtf(length_sq);
        const f32 inverse = 1.0f / aim.distance;
        aim.dir = aim.offset * inverse;
        aim.ahead = Dot(aim.facing, aim.dir);
        // The side: the direction crossed with the axis out of the plane.
        aim.side = Cross(aim.dir, Vector3(0.0f, 0.0f, 1.0f));
        aim.across = Dot(aim.facing, aim.side);
        aim.in_front = fabsf(aim.across) <= 350.0f;
        aim.near = fabsf(aim.offset.x) <= 50.0f;
        if (aim.in_front) {
            if (aim.near)
                aim.turn = Sign(stickX);
            else
                aim.turn = Sign(aim.across);
        } else {
            aim.turn = Sign(aim.across);
            if (fn_710097f1c8(self) != nullptr && aim.distance > 1e-5f)
                fn_71009e5114(self->outer->inner->move);
        }
    }
    return aim;
}
