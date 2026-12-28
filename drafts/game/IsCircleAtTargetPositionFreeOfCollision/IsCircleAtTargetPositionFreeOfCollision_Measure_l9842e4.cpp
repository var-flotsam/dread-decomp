// Unit 1454: measures where the grapple's target stands relative to a position: the flat offset to it, its
// distance and direction, the facing projected on that direction and on its side, and which way to turn.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>
#include <new>

#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "types.h"

using base::math::Vector3;

struct UnkMove_b152;
f32 fn_71009e5114(UnkMove_b152* self);

// The result as the caller holds it.
struct UnkPair_l983e00 {
    f32 x, y;
};

struct UnkAim_l983e00 {
    f32 field_0x0;
    f32 field_0x4;
    base::math::CVector3D field_0x8;
    base::math::CVector3D field_0x14;
    f32 field_0x20;
    f32 field_0x24;
    base::math::CVector3D field_0x28;
    UnkPair_l983e00 field_0x34;
    UnkPair_l983e00 field_0x3c;
    f32 field_0x44;
    UnkPair_l983e00 field_0x48;

    UnkAim_l983e00() {}
    UnkAim_l983e00(const UnkAim_l983e00& o)
        : field_0x0(o.field_0x0),
          field_0x4(o.field_0x4),
          field_0x8(o.field_0x8),
          field_0x14(o.field_0x14),
          field_0x20(o.field_0x20),
          field_0x24(o.field_0x24),
          field_0x28(o.field_0x28),
          field_0x34(o.field_0x34),
          field_0x3c(o.field_0x3c),
          field_0x44(o.field_0x44),
          field_0x48(o.field_0x48) {}
};
static_assert(sizeof(UnkAim_l983e00) == 0x50, "layout");

// The same result by what each part is.
struct UnkAimParts_l9842e4 {
    Vector3 offset{0.0f, 0.0f, 0.0f};  // 0x0
    f32 distance = 0.0f;               // 0xc
    Vector3 dir{0.0f, 0.0f, 0.0f};     // 0x10
    Vector3 side{0.0f, 0.0f, 0.0f};    // 0x1c
    Vector3 facing{0.0f, 0.0f, 0.0f};  // 0x28
    f32 ahead = 0.0f;                  // 0x34
    f32 across = 0.0f;                 // 0x38
    Vector3 up{0.0f, 0.0f, 0.0f};      // 0x3c
    bool in_front = false;             // 0x48
    bool near = false;                 // 0x49
    f32 turn = 0.0f;                   // 0x4c
};
static_assert(sizeof(UnkAimParts_l9842e4) == sizeof(UnkAim_l983e00), "layout");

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
        aim.up = Vector3(self->field_0x3e4, 0.0f, 0.0f);
    } else {
        const base::math::Matrix44& m = fn_710002614c(&owner->xform);
        aim.up = Vector3(m.m[2], m.m[6], m.m[10]);
    }

    aim.distance = 0.0f;
    const f32 length_sq = aim.offset.x * aim.offset.x + aim.offset.y * aim.offset.y + aim.offset.z * aim.offset.z;
    if (length_sq > 1e-5f) {
        aim.distance = sqrtf(length_sq);
        const f32 inverse = 1.0f / aim.distance;
        const Vector3 dir(inverse * aim.offset.x, inverse * aim.offset.y, inverse * aim.offset.z);
        aim.ahead = aim.facing.x * dir.x + aim.facing.y * dir.y + aim.facing.z * dir.z;
        aim.dir = dir;
        // The side: the direction crossed with the axis out of the plane.
        const Vector3 out(0.0f, 0.0f, 1.0f);
        aim.side.x = aim.dir.y * out.z - aim.dir.z * out.y;
        aim.side.y = aim.dir.z * out.x - aim.dir.x * out.z;
        aim.side.z = aim.dir.x * out.y - aim.dir.y * out.x;
        aim.across = aim.facing.x * aim.side.x + aim.facing.y * aim.side.y + aim.facing.z * aim.side.z;
        aim.near = fabsf(aim.offset.x) <= 50.0f;
        aim.in_front = fabsf(aim.across) <= 350.0f;
        if (!aim.in_front) {
            aim.turn = Sign(aim.across);
            if (fn_710097f1c8(self) != nullptr && aim.distance > 1e-5f)
                fn_71009e5114(self->outer->inner->move);
        } else if (!aim.near) {
            aim.turn = Sign(aim.across);
        } else {
            aim.turn = Sign(stickX);
        }
    }
    return aim;
}
