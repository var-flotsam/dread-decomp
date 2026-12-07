// CAutsniperShootAttack unit: decides whether the shot is blocked: clears the flag when the target is close,
// sets it when a box around the owner touches the target's body, or when the aim angle is out of range.
// Names and layouts are placeholders.
#include "base/math/CVector.h"
#include "game/UnkActor.h"
#include "game/UnkTU2510.h"
#include "game/UnkTU2689.h"
#include "types.h"

struct UnkRotatedShape_a48fe0;
struct UnkRotatedShapeDesc_a48fe0 {
    base::math::CVector2D center;
    base::math::CVector2D axis_x;
    base::math::CVector2D axis_y;
    base::math::CVector2D size;
    f32 angle;
    u32 field_0x24;
};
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

struct UnkAutsniperShape_l3d4864 {
    u8 pad_0x0[0x8];
    u8 body[0xc8];

    UnkAutsniperShape_l3d4864(const UnkRotatedShapeDesc_a48fe0& desc) {
        fn_7100d68324(reinterpret_cast<UnkRotatedShape_a48fe0*>(this), &desc);
    }
    ~UnkAutsniperShape_l3d4864() { fn_7100d6845c(reinterpret_cast<UnkRotatedShape_a48fe0*>(this)); }
};

static inline f32 DistanceSq(const base::math::CVector3D& a, const base::math::CVector3D& b) {
    f32 dx = a.x - b.x;
    f32 dy = a.y - b.y;
    f32 dz = a.z - b.z;
    return dx * dx + dy * dy + dz * dz;
}

void fn_71003d4864(UnkAutsniperAttack_l3d4864* self, bool* blocked) {
    if (fn_7100d7c990(self->owner)) {
        UnkActor* target = fn_7100d7c990(self->owner);
        base::math::CVector3D b = {target->field_0x44, target->field_0x54, target->field_0x64};
        UnkActor* owner = self->owner;
        base::math::CVector3D a = {owner->field_0x44, owner->field_0x54, owner->field_0x64};
        f32 distSq = DistanceSq(a, b);
        f32 limit = self->tunables->distance;
        if (distSq < limit * limit)
            *blocked = false;
        void* body = fn_71010d7a6c(fn_7100d7c990(self->owner)->field_0x200);
        if (body && !*blocked) {
            UnkActor* o = self->owner;
            f32 size = o->field_0x37c + o->field_0x37c;
            base::math::CVector2D position;
            {
                base::math::CVector3D translation = {o->field_0x44, o->field_0x54, o->field_0x64};
                fn_710007b430(&position, &translation);
            }
            UnkRotatedShapeDesc_a48fe0 desc;
            desc.center = position;
            desc.axis_x = {1.0f, 0.0f};
            desc.axis_y = {-0.0f, 1.0f};
            desc.size = {size, size};
            desc.angle = 0.0f;
            desc.field_0x24 = 0;
            UnkAutsniperShape_l3d4864 shape(desc);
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
