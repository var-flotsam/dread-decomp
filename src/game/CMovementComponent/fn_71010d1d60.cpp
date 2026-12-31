// CMovementComponent unit (tools/tu_map.py unit 2688): moves the owner to a position. Unless the owner
// plays an ignore-gravity or flying track, the position is first dropped onto the ground under it
// (fn_71010d15d0, lifted by the shape's radius).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "base/math/Vector3.h"
#include "base/reflection/UnkClassGetters.h"
#include "game/CAnimationComponent.h"
#include "game/CMovementComponent.h"
#include "game/UnkActor.h"
#include "game/UnkAnimationComponent.h"
#include "types.h"

using base::math::CVector3D;
using base::math::Vector3;

struct UnkMovementShape_l0d1d60 {
    u8 pad_0x0[0x60];
    f32 radius;
};

struct UnkMovementOwner_l0d1d60;

struct UnkMovementOwnerVtable_l0d1d60 {
    u8 pad_0x0[0xd0];
    void (*SetPosition)(UnkMovementOwner_l0d1d60* self, const Vector3* pos, bool force);
};

struct UnkMovementOwner_l0d1d60 {
    UnkMovementOwnerVtable_l0d1d60* vtable;
    u8 pad_0x8[0x218];
    UnkAnimationComponent* animation;
    UnkMovementShape_l0d1d60* shape;
};

struct UnkMovement_l0d1d60;

struct UnkMovementVtable_l0d1d60 {
    u8 pad_0x0[0x190];
    void (*OnMoveTo)(UnkMovement_l0d1d60* self, const Vector3* pos);
};

struct UnkMovement_l0d1d60 {
    UnkMovementVtable_l0d1d60* vtable;
    u8 pad_0x8[0x28];
    UnkMovementOwner_l0d1d60* owner;
};

// Whether the actor's animation component plays an ignore-gravity track.
inline bool IgnoresGravity(UnkActor* actor) {
    UnkAnimationComponent* animation = static_cast<UnkAnimationComponent*>(actor->field_0x220);
    return animation && fn_710117b348(animation, fn_7100d0c7a8());
}

// Whether the owner's animation component plays a flying track.
inline bool Flies(UnkMovementOwner_l0d1d60* owner) {
    UnkAnimationComponent* animation = owner->animation;
    return animation && fn_710117b348(animation, fn_7100cf96a8());
}

void fn_71010d1d60(UnkMovement_l0d1d60* self, const Vector3* pos) {
    Vector3 target = *pos;
    Vector3 ground(0.0f, 0.0f, 0.0f);
    if (!IgnoresGravity(reinterpret_cast<UnkActor*>(self->owner)) && !Flies(self->owner)) {
        if (fn_71010d15d0(reinterpret_cast<char*>(self), reinterpret_cast<const CVector3D*>(pos),
                          reinterpret_cast<UnkProbeResult*>(&ground), self->owner->shape->radius)) {
            target = ground;
            target.y += self->owner->shape->radius;
        }
    }
    UnkAnimationComponent* animation = self->owner->animation;
    if (!(animation && fn_710117aaac(animation, fn_7100d11078(), 0.0f)))
        self->vtable->OnMoveTo(self, &target);
    UnkMovementOwner_l0d1d60* owner = self->owner;
    owner->vtable->SetPosition(owner, &target, true);
}
