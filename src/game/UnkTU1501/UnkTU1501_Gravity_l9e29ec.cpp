// Unit 1501 (CSamusMovement): applies gravity to the movement's +0x208 accumulator, tweaked by the
// gravity, grapple and no-jumping-gravity tracks, with the projection on the supplied tangent
// subtracted when +0x3a8 is set and +0x6f4 is clear.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CMeleeComponent.h"
#include "game/CMovementComponent.h"
#include "game/CSamusGrappleMovementState.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkSamusMovement_l9e13b4.h"
#include "game/UnkTU1501.h"
#include "reflected/CCharClassApplyNoJumpingGravityFactorTrack.h"
#include "reflected/CCharClassHangTrack.h"
#include "reflected/CCharClassTweakGravityTrack.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/math/Vector3.h"
#include "types.h"

// The grapple movement tunable (g_tunable_samus_grapple_movement_state).
struct UnkGrappleTunable_l9e29ec {
    u8 pad_0x0[0xa8];
    f32 gravity_factor;
};

static inline bool InGrappleTrack(UnkSamusMovement_l9e13b4* self) {
    UnkAnimationComponent* anim = self->owner->animation;
    return anim && fn_710117b348(anim, fn_7100d001f8());
}

static inline base::math::Vector3 Scaled_l9e29ec(const base::math::Vector3& v, f32 scale) {
    base::math::Vector3 out;
    out.x = v.x * scale;
    out.y = v.y * scale;
    out.z = v.z * scale;
    return out;
}

static const f32 kGravity = 3700.0f;

void fn_71009e29ec(UnkSamusMovement_l9e13b4* self, const base::math::Vector3* normal) {
    if (fn_71010d0e38(reinterpret_cast<UnkMovement_71010d0e38*>(self)))
        return;
    UnkAnimationComponent* anim = self->owner->animation;
    if (anim && fn_710117b348(anim, CCharClassHangTrack::refl_GetClass()))
        return;
    if (!self->vtable->vf_0x180(self)) {
        self->field_0x1dc = 0.0f;
        return;
    }

    UnkTrackQuery query = {CCharClassTweakGravityTrack::refl_GetClass(), nullptr, -1.0f};
    f32 tweak = kGravity;
    f32 min_air_time = 0.0f;
    UnkAnimationComponent* tracks = self->owner->animation;
    if (tracks) {
        fn_710117b08c(tracks, &query);
        if (query.result) {
            CCharClassTweakGravityTrack* track = static_cast<CCharClassTweakGravityTrack*>(query.result);
            tweak = track->fGravity;
            min_air_time = track->fMinTimeOnAirToApply;
        }
    }
    f32 gravity = self->air_time < min_air_time ? kGravity : tweak;

    if (InGrappleTrack(self))
        gravity = reinterpret_cast<const UnkGrappleTunable_l9e29ec&>(g_tunable_samus_grapple_movement_state).gravity_factor * kGravity;

    anim = self->owner->animation;
    if (anim && fn_710117b348(anim, CCharClassApplyNoJumpingGravityFactorTrack::refl_GetClass())) {
        gravity *= self->value;
    } else if (self->field_0x1dc > 0.0f) {
        if ((!self->field_0x22fa && !InGrappleTrack(self) && !fn_710092b604(self->owner->melee)) ||
            self->jump.field_0x8)
            gravity *= self->value;
    }

    f32 dz = gravity * 0.0f;
    f32 dy = -gravity;
    f32 dx = dz;
    if (self->sliding && !self->field_0x6f4) {
        f32 dot = dx * normal->x + normal->y * dy + dx * normal->z;
        const base::math::Vector3 along = Scaled_l9e29ec(*normal, dot);
        dz = dz - along.z;
        dx = dx - along.x;
        dy = dy - along.y;
    }
    UnkVec3_l9e29ec v = self->velocity;
    self->velocity = {dx + v.x, dy + v.y, dz + v.z};
}
