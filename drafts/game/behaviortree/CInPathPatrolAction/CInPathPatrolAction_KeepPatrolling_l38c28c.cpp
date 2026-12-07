// CInPathPatrolAction's unit (tools/tu_map.py unit 488): whether the patrol goes on: the target is far enough
// away, or (when the path may change near the target) a box around the actor meets the target's movement body
// while the actor faces away from it; else whether the owner's +0x121e flag is not 1. Names and layouts are placeholders.
#include <math.h>
#include "base/math/CVector.h"
#include "base/math/Vector3.h"
#include "game/UnkActor.h"
#include "game/UnkTU2510.h"
#include "game/UnkTU2689.h"
#include "types.h"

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

struct UnkPatrolShape_l38c28c;
void fn_7100d6845c(UnkPatrolShape_l38c28c* self);

// A rotated box shape built on the stack.
struct UnkPatrolShape_l38c28c {
    void* vtable;
    u8 body[0xd0];  // 0x8

    explicit UnkPatrolShape_l38c28c(const UnkRotatedShapeDesc_a48fe0* desc) {
        fn_7100d68324(reinterpret_cast<UnkRotatedShape_a48fe0*>(this), desc);
    }
    ~UnkPatrolShape_l38c28c() { fn_7100d6845c(this); }
};

struct UnkFacing_l38c28c {
    void** vtable;
    base::math::Vector3 vf_0x370() {
        return reinterpret_cast<base::math::Vector3 (*)(UnkFacing_l38c28c*)>(vtable[0x370 / 8])(this);
    }
};

struct UnkPatrolOwner_l38c28c {
    u8 pad_0x0[0x121e];
    u8 field_0x121e;
};

struct UnkInPathPatrolAction_l38c28c {
    u8 pad_0x0[0x18];
    UnkActor* actor;  // 0x18
    u8 pad_0x20[0x10];
    UnkPatrolOwner_l38c28c* owner;  // 0x30
    u8 pad_0x38[0x61];
    bool wants_modify_path_if_target_near;  // 0x99
    u8 pad_0x9a[0x36];
    f32 min_dist_to_go_away;  // 0xd0
};
static_assert(__builtin_offsetof(UnkInPathPatrolAction_l38c28c, min_dist_to_go_away) == 0xd0, "layout");

// The actor's position on the 2D plane.
inline base::math::CVector2D Position2D(UnkActor* actor) {
    base::math::CVector3D translation = {actor->field_0x44, actor->field_0x54, actor->field_0x64};
    base::math::CVector2D position;
    fn_710007b430(&position, &translation);
    return position;
}

bool fn_710038c28c(UnkInPathPatrolAction_l38c28c* self) {
    UnkActor* target = fn_7100d7c990(self->actor);
    if (!target)
        return false;
    f32 tx = target->field_0x44;
    f32 ty = target->field_0x54;
    f32 tz = target->field_0x64;
    UnkActor* own = self->actor;
    f32 ox = own->field_0x44;
    f32 oy = own->field_0x54;
    f32 oz = own->field_0x64;
    f32 dx = tx - ox;
    f32 dy = ty - oy;
    f32 dz = tz - oz;
    f32 dist_sq = dx * dx + dy * dy + dz * dz;
    f32 min_sq = self->min_dist_to_go_away * self->min_dist_to_go_away;
    bool keep = dist_sq > min_sq;
    if (self->wants_modify_path_if_target_near) {
        void* body = fn_71010d7a6c(fn_7100d7c990(self->actor)->field_0x200);
        if (body && self->actor->field_0x2a0) {
            UnkRotatedShapeDesc_a48fe0 desc;
            {
                base::math::CVector2D center = Position2D(self->actor);
                desc.center = {center.x, center.y};
            }
            desc.axis_x = {1.0f, 0.0f};
            desc.axis_y = {-0.0f, 1.0f};
            f32 extent = self->actor->field_0x37c + self->actor->field_0x37c;
            desc.size = {extent, extent};
            desc.angle = 0.0f;
            desc.field_0x24 = 0;
            UnkPatrolShape_l38c28c shape(&desc);
            bool hit = fn_7100d57ca0(reinterpret_cast<UnkLavaDropsShape_A2_b71*>(&shape), shape.body, body,
                                     nullptr, 0);
            UnkActor* actor = self->actor;
            f32 ex = target->field_0x44 - actor->field_0x44;
            f32 ey = target->field_0x54 - actor->field_0x54;
            f32 ez = target->field_0x64 - actor->field_0x64;
            f32 inv = 1.0f / (sqrtf(ex * ex + ey * ey + ez * ez) + 0.0001f);
            ex *= inv;
            ey *= inv;
            ez *= inv;
            base::math::Vector3 facing = static_cast<UnkFacing_l38c28c*>(actor->field_0x218)->vf_0x370();
            keep = (dist_sq > min_sq) | (hit & (ex * facing.x + ey * facing.y + ez * facing.z < 0.001f));
        }
    }
    if (keep)
        return true;
    return self->owner->field_0x121e != 1;
}
