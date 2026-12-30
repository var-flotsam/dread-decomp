// CScorpiusPoisonousSpitMovementComponent's unit (tools/tu_map.py unit 1029): after the base movement update
// (fn_71010d1a90) the owner (+0x30) is turned to face along the velocity at +0x4b8 (its z angle, offset by pi)
// through its transform (+0x38) and its slot 0x118 (with mode 2), then its +0x3c0 is set.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "game/UnkActorSlot0x118.h"
#include "game/UnkMovementComponent.h"
#include "game/UnkXformNode.h"
#include "types.h"

struct UnkSpitMovement_ovb0124 {
    u8 pad_0x0[0x30];
    UnkGrabComponentActor* owner;  // 0x30
    u8 pad_0x38[0x480];
    f32 vx, vy, vz;  // 0x4b8
};

void CScorpiusPoisonousSpitMovementComponent_FaceAlongVelocity(UnkSpitMovement_ovb0124* self, f32 dt) {
    fn_71010d1a90(reinterpret_cast<UnkMovementComponent*>(self), dt);
    f32 inv = 1.0f / (sqrtf(self->vx * self->vx + self->vy * self->vy + self->vz * self->vz) + 0.0001f);
    f32 x = self->vx * inv;
    f32 y = self->vy * inv;
    UnkGrabComponentActor* owner = self->owner;
    f32 angle = atan2f(y, x) + 3.1415927f;
    owner->xform.SetAngle(base::math::Vector3(0.0f, 0.0f, angle));
    s32 mode = 2;
    ActorSlot_0x118(owner, &owner->xform, &mode);
    owner->field_0x3c0 = true;
}
