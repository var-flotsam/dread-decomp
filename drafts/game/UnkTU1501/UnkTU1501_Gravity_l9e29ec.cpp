// Unit 1501 (CSamusMovement): applies gravity to the movement's velocity while airborne, tweaked by the
// gravity, grapple and no-jumping-gravity tracks, and kept along the slope when sliding.
// Names and layouts are placeholders.
// NOTE: this text matched (100%) when fn_71009e29ec took (UnkMovement_l9e29ec* self, const UnkVec3_l9e29ec* normal)
// directly, with plain bool fields at 0x22fa and 0x2308; with the declared signature and the cast below
// it is 88.6% (the 0x22fa base address is no longer kept in x22).
#include "game/CMeleeComponent.h"
#include "game/CMovementComponent.h"
#include "game/CSamusGrappleMovementState.h"
#include "game/UnkAnimationComponent.h"
#include "reflected/CCharClassApplyNoJumpingGravityFactorTrack.h"
#include "reflected/CCharClassHangTrack.h"
#include "reflected/CCharClassTweakGravityTrack.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/math/Vector3.h"
#include "types.h"

struct UnkVec3_l9e29ec {
    f32 x, y, z;
};

struct UnkOwner_l9e29ec {
    u8 pad_0x0[0x220];
    UnkAnimationComponent* animation;
    u8 pad_0x228[0x2f8 - 0x228];
    UnkMeleeComponent* melee;
};
static_assert(__builtin_offsetof(UnkOwner_l9e29ec, melee) == 0x2f8, "UnkOwner_l9e29ec layout");

// The grapple movement tunable (g_unk_717273ba88).
struct UnkGrappleTunable_l9e29ec {
    u8 pad_0x0[0xa8];
    f32 gravity_factor;
};

// Two flags of the movement, at +0x22fa.
struct UnkFlags_l9e29ec {
    bool field_0x0;
    u8 pad_0x1[0xd];
    bool field_0xe;
};

struct UnkMovement_l9e29ec;
struct UnkMovementVtable_l9e29ec {
    void* slots[0x180 / 8];
    bool (*vf_0x180)(UnkMovement_l9e29ec* self);
};

struct UnkMovement_l9e29ec {
    UnkMovementVtable_l9e29ec* vtable;
    u8 pad_0x8[0x28];
    UnkOwner_l9e29ec* owner;  // 0x30
    u8 pad_0x38[0x1dc - 0x38];
    f32 field_0x1dc;
    u8 pad_0x1e0[0x200 - 0x1e0];
    f32 air_time;  // 0x200
    u8 pad_0x204[4];
    UnkVec3_l9e29ec velocity;  // 0x208
    u8 pad_0x214[0x3a8 - 0x214];
    bool sliding;  // 0x3a8
    u8 pad_0x3a9[0x6f4 - 0x3a9];
    bool field_0x6f4;
    u8 pad_0x6f5[0x2290 - 0x6f5];
    f32 gravity_factor;  // 0x2290
    u8 pad_0x2294[0x22fa - 0x2294];
    UnkFlags_l9e29ec flags;  // 0x22fa

    bool InGrappleTrack() {
        UnkAnimationComponent* anim = owner->animation;
        return anim && fn_710117b348(anim, fn_7100d001f8());
    }
};
static_assert(__builtin_offsetof(UnkMovement_l9e29ec, flags) == 0x22fa, "UnkMovement_l9e29ec layout");

static const f32 kGravity = 3700.0f;

// The caller's name for the movement (UnkTU1501_Update_l9e13b4.cpp).
struct UnkSamusMovement_l9e13b4;

void fn_71009e29ec(UnkSamusMovement_l9e13b4* movement, const base::math::Vector3* normal) {
    UnkMovement_l9e29ec* self = reinterpret_cast<UnkMovement_l9e29ec*>(movement);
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

    if (self->InGrappleTrack())
        gravity = reinterpret_cast<const UnkGrappleTunable_l9e29ec&>(g_unk_717273ba88).gravity_factor * kGravity;

    anim = self->owner->animation;
    if (anim && fn_710117b348(anim, CCharClassApplyNoJumpingGravityFactorTrack::refl_GetClass())) {
        gravity *= self->gravity_factor;
    } else if (self->field_0x1dc > 0.0f) {
        const UnkFlags_l9e29ec& flags = self->flags;
        if ((!flags.field_0x0 && !self->InGrappleTrack() && !fn_710092b604(self->owner->melee)) ||
            flags.field_0xe)
            gravity *= self->gravity_factor;
    }

    f32 dz = gravity * 0.0f;
    f32 dy = -gravity;
    f32 dx = dz;
    if (self->sliding && !self->field_0x6f4) {
        f32 dot = dx * normal->x + normal->y * dy + dx * normal->z;
        f32 px = normal->x * dot;
        f32 py = normal->y * dot;
        f32 pz = normal->z * dot;
        dz = dz - pz;
        dx = dx - px;
        dy = dy - py;
    }
    UnkVec3_l9e29ec v = self->velocity;
    self->velocity = {dx + v.x, dy + v.y, dz + v.z};
}
