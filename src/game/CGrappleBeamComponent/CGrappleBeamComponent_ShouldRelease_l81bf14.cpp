// CGrappleBeamComponent's unit: decides from a contact whether the grapple should give way to the
// other actor, from the geometry across the beam's axis.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/math/CVector.h"
#include "base/math/CVectorOps.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;

struct UnkGrappleActor_l81bf14 {
    u8 pad_0x0[0x38];
    f32 placement[16];  // 0x38
};

struct UnkGrappleEntity_l81bf14 {
    u8 pad_0x0[0x30];
    UnkGrappleActor_l81bf14* actor;  // 0x30
};

struct UnkGrappleMovement_l81bf14 {
    u8 pad_0x0[0x9ec];
    CVector2D velocity;  // 0x9ec
};

struct UnkGrappleTarget_l81bf14 {
    u8 pad_0x0[0x10c];
    CVector3D direction;  // 0x10c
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
    UnkGrappleActor_l81bf14* actor;  // 0x30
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
    UnkGrappleEntity_l81bf14* other;  // 0x8
};

inline CVector3D Position(const UnkGrappleActor_l81bf14* actor) {
    return CVector3D{actor->placement[3], actor->placement[7], actor->placement[11]};
}



// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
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
        const CVector3D position = Position(self->actor);
        fn_710007b430(&self_pos, &position);
    }
    CVector2D other_pos;
    {
        const CVector3D position = Position(msg->other->actor);
        fn_710007b430(&other_pos, &position);
    }
    const CVector2D delta = base::math::operator-(other_pos, self_pos);
    {
        CVector2D point;
        fn_710007b430(&point, &contact->point);
        if (!(delta.x * (point.x - self_pos.x) >= 0.0f)) {
            return false;
        }
    }

    const UnkGrappleTarget_l81bf14* target = self->owner->components->target;
    if (target == nullptr) {
        return false;
    }
    CVector2D direction;
    fn_710007b430(&direction, &target->direction);
    if (!(base::math::LengthSq(direction) > 1.1920929e-7f)) {
        return false;
    }

    const CVector2D side{-axis.y, axis.x};
    CVector2D velocity = {0.0f, 0.0f};
    if (const UnkGrappleMovement_l81bf14* movement = self->owner->components->movement) {
        velocity = movement->velocity;
    }

    CVector2D heading = delta;
    const f32 length = base::math::Length(heading);
    if (length != 0.0f) {
        const f32 scale = 1.0f / length;
        heading.x *= scale;
        heading.y *= scale;
    }

    const f32 offset = base::math::Dot(delta, side);
    const f32 direction_across = base::math::Dot(direction, side);
    const f32 velocity_across = base::math::Dot(velocity, side);

    bool release = offset * direction_across > 0.0f && fabsf(direction_across) >= 10.0f;
    if (offset * velocity_across > 0.0f) {
        release = true;
    }
    if (velocity.x * heading.x > 0.0f) {
        release = true;
    }
    return release;
}
