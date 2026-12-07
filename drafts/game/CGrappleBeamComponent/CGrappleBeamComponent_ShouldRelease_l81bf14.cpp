// CGrappleBeamComponent's unit: decides from a contact whether the grapple should give way: the other
// actor must lie on the far side along the beam's axis, and the motion must push across it.
// Names and layouts are placeholders.
#include <math.h>

#include "base/math/CVector.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;

struct UnkGrappleTransform_l81bf14 {
    u8 pad_0x0[0x44];
    f32 x;  // 0x44
    u8 pad_0x48[0xc];
    f32 y;  // 0x54
    u8 pad_0x58[0xc];
    f32 z;  // 0x64
};

struct UnkGrappleActor_l81bf14 {
    u8 pad_0x0[0x30];
    UnkGrappleTransform_l81bf14* transform;  // 0x30
};

struct UnkGrappleMovement_l81bf14 {
    u8 pad_0x0[0x9ec];
    f32 vel_x;  // 0x9ec
    f32 vel_y;  // 0x9f0
};

struct UnkGrappleTarget_l81bf14 {
    u8 pad_0x0[0x10c];
    CVector3D dir;  // 0x10c
};

struct UnkGrappleComponents_l81bf14 {
    u8 pad_0x0[0x1d8];
    UnkGrappleMovement_l81bf14* movement;  // 0x1d8
    u8 pad_0x1e0[0x28];
    UnkGrappleTarget_l81bf14* target;  // 0x208
};

struct UnkGrappleOwner_l81bf14 {
    u8 pad_0x0[0x18];
    UnkGrappleComponents_l81bf14* components;  // 0x18
};

struct UnkGrappleBeam_l81bf14 {
    u8 pad_0x0[0x30];
    UnkGrappleTransform_l81bf14* transform;  // 0x30
    u8 pad_0x38[0x8];
    CVector3D axis;  // 0x40
    u8 pad_0x4c[0x4e4];
    UnkGrappleOwner_l81bf14* owner;  // 0x530
};

struct UnkGrappleContact_l81bf14 {
    u8 pad_0x0[0x14];
    CVector3D point;  // 0x14
    u8 pad_0x20[0x10];
    f32 depth;  // 0x30
};

struct UnkGrappleMessage_l81bf14 {
    u32 kind;                         // 0x0
    UnkGrappleActor_l81bf14* other;  // 0x8
};

static inline CVector3D Translation(const UnkGrappleTransform_l81bf14* t) {
    return CVector3D{t->x, t->y, t->z};
}

bool fn_710081bf14(UnkGrappleBeam_l81bf14* self, const UnkGrappleContact_l81bf14* contact,
                   const UnkGrappleMessage_l81bf14* msg) {
    if (msg->kind - 1 > 1) {
        return false;
    }
    if (!(contact->depth < 0.0f)) {
        return false;
    }
    CVector2D axis;
    fn_710007b430(&axis, &self->axis);
    if (!(axis.y >= 0.0f)) {
        return false;
    }

    CVector2D self_pos;
    {
        CVector3D pos = Translation(self->transform);
        fn_710007b430(&self_pos, &pos);
    }
    CVector2D other_pos;
    {
        CVector3D pos = Translation(msg->other->transform);
        fn_710007b430(&other_pos, &pos);
    }
    f32 dx = other_pos.x - self_pos.x;
    {
        CVector2D point;
        fn_710007b430(&point, &contact->point);
        if (!(dx * (point.x - self_pos.x) >= 0.0f)) {
            return false;
        }
    }

    UnkGrappleTarget_l81bf14* target = self->owner->components->target;
    if (target == nullptr) {
        return false;
    }
    CVector2D dir;
    fn_710007b430(&dir, &target->dir);
    if (!(dir.x * dir.x + dir.y * dir.y > 1.1920929e-7f)) {
        return false;
    }

    f32 dy = other_pos.y - self_pos.y;
    f32 perp_x = -axis.y;
    f32 perp_y = axis.x;
    UnkGrappleMovement_l81bf14* movement = self->owner->components->movement;
    f32 vel_x = 0.0f;
    f32 vel_y = 0.0f;
    if (movement != nullptr) {
        vel_x = movement->vel_x;
        vel_y = movement->vel_y;
    }

    f32 len = sqrtf(dx * dx + dy * dy);
    f32 nx = dx;
    if (len != 0.0f) {
        nx = dx * (1.0f / len);
    }

    f32 side = dx * perp_x + dy * perp_y;
    f32 dir_side = dir.x * perp_x + perp_y * dir.y;
    f32 vel_side = vel_x * perp_x + perp_y * vel_y;

    bool pushing = (side * dir_side > 0.0f) & (fabsf(dir_side) >= 10.0f);
    bool moving = side * vel_side > 0.0f;
    bool toward = vel_x * nx > 0.0f;
    return moving | pushing | toward;
}
