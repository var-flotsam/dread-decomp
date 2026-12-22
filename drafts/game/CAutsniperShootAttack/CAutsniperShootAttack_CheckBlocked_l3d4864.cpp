// CAutsniperShootAttack unit: decides whether the shot is blocked: clears the flag when the target is close,
// sets it when a box around the owner touches the target's body, or when the aim angle is out of range.
// Names and layouts are placeholders.
#include "base/math/CVector.h"
#include "base/math/CVectorOps.h"
#include "game/UnkActor.h"
#include "game/UnkTU2510.h"
#include "game/UnkTU2689.h"
#include "types.h"
#include <math.h>

// What the rotated shape is built from: its centre, its rotation, its two extents and its angle.
struct UnkRotatedShapeDesc_a48fe0 {
    base::math::CVector2D center;  // 0x0
    base::math::CVector2D axis_x;  // 0x8
    base::math::CVector2D axis_y;  // 0x10
    base::math::CVector2D size;    // 0x18
    f32 angle;                     // 0x20
    u32 field_0x24;                // 0x24
};

struct UnkRotatedShape_a48fe0;
void fn_7100d68324(UnkRotatedShape_a48fe0* self, const UnkRotatedShapeDesc_a48fe0* desc);
void fn_7100d6845c(UnkRotatedShape_a48fe0* self);

struct UnkAutsniperTunables_l3d4864 {
    u8 pad_0x0[0x120];
    f32 distance;  // 0x120
};

struct UnkAutsniperAttack_l3d4864 {
    u8 pad_0x0[0x8];
    UnkActor* owner;  // 0x8
    u8 pad_0x10[0x18];
    UnkAutsniperTunables_l3d4864* tunables;  // 0x28
    u8 pad_0x30[0x84];
    f32 aim_angle;  // 0xb4
};

// A rotated shape on the stack.
struct UnkAutsniperShape_l3d4864 {
    u8 pad_0x0[0x8];
    u8 body[0xd0];

    UnkAutsniperShape_l3d4864(const UnkRotatedShapeDesc_a48fe0& desc) {
        fn_7100d68324(reinterpret_cast<UnkRotatedShape_a48fe0*>(this), &desc);
    }
    ~UnkAutsniperShape_l3d4864() { fn_7100d6845c(reinterpret_cast<UnkRotatedShape_a48fe0*>(this)); }
};

inline base::math::CVector3D Translation(const UnkActor* actor) {
    base::math::CVector3D translation;
    translation.x = actor->field_0x44;
    translation.y = actor->field_0x54;
    translation.z = actor->field_0x64;
    return translation;
}

inline base::math::CVector2D Projected(const base::math::CVector3D& v) {
    base::math::CVector2D out;
    fn_710007b430(&out, &v);
    return out;
}

inline UnkRotatedShapeDesc_a48fe0 Desc(const base::math::CVector2D& center, f32 size, f32 angle) {
    UnkRotatedShapeDesc_a48fe0 desc;
    desc.center = center;
    desc.axis_x = {cosf(angle), sinf(angle)};
    desc.axis_y = {-sinf(angle), cosf(angle)};
    desc.size = {size, size};
    desc.angle = angle;
    desc.field_0x24 = 0;
    return desc;
}

void fn_71003d4864(UnkAutsniperAttack_l3d4864* self, bool* blocked) {
    if (fn_7100d7c990(self->owner)) {
        const base::math::CVector3D target = Translation(fn_7100d7c990(self->owner));
        f32 distSq = base::math::DistanceSq(Translation(self->owner), target);
        f32 limit = self->tunables->distance;
        if (distSq < limit * limit)
            *blocked = false;
        void* body = fn_71010d7a6c(fn_7100d7c990(self->owner)->field_0x200);
        const bool already_blocked = *blocked;
        if (body && !already_blocked) {
            const UnkActor* owner = self->owner;
            f32 size = owner->field_0x37c + owner->field_0x37c;
            f32 angle = 0.0f;
            UnkAutsniperShape_l3d4864 shape(Desc(Projected(Translation(owner)), size, angle));
            if (fn_7100d57ca0(reinterpret_cast<UnkLavaDropsShape_A2_b71*>(&shape), shape.body, body, nullptr, 0))
                *blocked = true;
        }
        if (!*blocked) {
            f32 angle = self->aim_angle;
            if (angle > 1.83f || angle < -2.36f)
                *blocked = true;
        }
    }
}
