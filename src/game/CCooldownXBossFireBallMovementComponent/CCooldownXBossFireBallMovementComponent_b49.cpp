// CCooldownXBossFireBallMovementComponent (tools/tu_map.py): after the base movement update
// (fn_7100ac3a78, src/game/CNailongThornMovementComponent/CNailongThornMovementComponent.cpp) turns the
// owner (+0x30) to the angles (0, -pi/2, 0) through its transform (+0x38, game/UnkXformNode.h) and its
// slot 0x118 (with mode 2), then sets its +0x3c0.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CProjectileMovement.h"
#include "game/UnkActorSlot0x118.h"
#include "game/UnkXformNode.h"
#include "types.h"

struct UnkNailongThornMovement;

struct UnkFireBallMovement_b49 {
    u8 pad_0x0[0x30];
    UnkGrabComponentActor* owner;
};

void CCooldownXBossFireBallMovementComponent_UpdateWithFixedOwnerAngle(UnkFireBallMovement_b49* self, f32 dt) {
    fn_7100ac3a78(reinterpret_cast<UnkNailongThornMovement*>(self), dt);
    UnkGrabComponentActor* owner = self->owner;
    owner->xform.SetAngle(base::math::Vector3(0.0f, -1.5707964f, 0.0f));
    s32 mode = 2;
    ActorSlot_0x118(owner, &owner->xform, &mode);
    owner->field_0x3c0 = true;
}
