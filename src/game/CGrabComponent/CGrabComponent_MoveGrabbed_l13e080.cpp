// build-flags: debug-info
// CGrabComponent (unit 2709): moves the grabbed actor for a frame while its grabber holds it. Its own movement gives
// the step; the grab's push and the root motion of a CCharClassGrabAddRootMotionTrack are added, and the place is
// probed.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../../src/game_5821e4/UnkStatics_710113f730.h"
#include "base/math/CVector.h"
#include "base/math/CVectorOps.h"
#include "base/math/Matrix44.h"
#include "base/math/UnkZeroVector3.h"
#include "base/math/Vector3.h"
#include "game/CAnimationComponent.h"
#include "game/CCharacterMovement.h"
#include "game/CGrabComponent.h"
#include "game/CMovementComponent.h"
#include "game/MovementStep.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkXformNode.h"
#include "reflected/CCharClassGrabAddRootMotionTrack.h"
#include "types.h"

using base::math::CVector3D;
using base::math::Vector3;

struct CGrabComponent;
struct UnkGrabTarget_l13cf3c;
struct UnkMoveState_l9788f4;
struct UnkMoveSource_l9788f4;
struct UnkGrabActor_l13dbb4;
struct UnkGrabComponent_l13def8;

void CGrabComponent_ProbeTargetColliderPosition(CGrabComponent* self, Transform* out, UnkGrabTarget_l13cf3c* target,
                                                const Transform* from, const base::math::Vector3* a, const base::math::Vector3* b, f32 radius);
extern f32 g_unk_7101647568;  // the units a track's distance is in
extern const CVector3D g_unk_710164cfe8 __attribute__((visibility("hidden")));  // the zero vector

struct UnkGrabAI_l13e080;

struct UnkMovedActor_l13e080 {
    u8 pad_0x0[0x38];
    Transform xform;  // 0x38
    u8 pad_0x94[0x1f0 - 0x94];
    UnkMovement3_ovb0048* movement;  // 0x1f0
    u8 pad_0x1f8[0x28];
    UnkAnimationComponent* animation;  // 0x220
    u8 pad_0x228[0x18];
    UnkGrabAI_l13e080* ai;  // 0x240
};
static_assert(__builtin_offsetof(UnkMovedActor_l13e080, movement) == 0x1f0, "");

// A push that lasts for `time`, damping the other motion meanwhile.
struct UnkGrabPush_l13e080 {
    Vector3 velocity;
    Vector3 damping;  // 0xc
    f32 time;         // 0x18

    // The motion `v` with this push's share of the frame.
    Vector3 Apply(const Vector3& v, const f32& dt) const {
        const Vector3 added(velocity.x * dt, velocity.y * dt, velocity.z * dt);
        const Vector3 kept(v.x * damping.x, v.y * damping.y, v.z * damping.z);
        return Vector3(added.x + kept.x, added.y + kept.y, added.z + kept.z);
    }
};

struct UnkGrabComponent_l13e080 {
    u8 pad_0x0[0x1ac];
    UnkGrabPush_l13e080 push;  // 0x1ac
};

// The AI component may change the root motion (slot 0x600).
static inline void AdjustRootMotion_l13e080(UnkGrabAI_l13e080* ai, CVector3D* motion) {
    typedef void (*Fn)(UnkGrabAI_l13e080*, CVector3D*);
    (*reinterpret_cast<Fn**>(ai))[0x600 / 8](ai, motion);
}

static inline CVector3D Scaled_l13e080(f32 s, CVector3D v) {
    CVector3D r = v;
    r.x *= s;
    r.y *= s;
    r.z *= s;
    return r;
}

// The motion a CCharClassGrabAddRootMotionTrack adds over its length.
static inline CVector3D Motion_l13e080(const base::global::timeline::CTrack* track) {
    return reinterpret_cast<const CVector3D&>(static_cast<const CCharClassGrabAddRootMotionTrack*>(track)->fX);
}

static inline f32 Sign_l13e080(f32 v) {
    return static_cast<f32>((v > 0.0f) - (v < 0.0f));
}

void fn_710113e080(UnkGrabComponent_l13def8* component, UnkGrabActor_l13dbb4* target, f32 dt) {
    using base::math::operator+;
    using base::math::operator*;
    UnkGrabComponent_l13e080* self = reinterpret_cast<UnkGrabComponent_l13e080*>(component);
    UnkMovedActor_l13e080* actor = reinterpret_cast<UnkMovedActor_l13e080*>(target);
    UnkMovement3_ovb0048* movement = actor->movement;
    if (!movement)
        return;

    MovementStep step;
    fn_71009788f4(reinterpret_cast<UnkMoveState_l9788f4*>(&step), dt, reinterpret_cast<const UnkMoveSource_l9788f4*>(actor));

    UnkAnimationComponent* animation = actor->animation;
    if (animation)
        fn_710117ab64(animation, false, &g_unk_7172a090e8.field_0x20);
    Vector3 extra(0.0f, 0.0f, 0.0f);
    fn_71010d1e88(movement, &step.end, &step.full_displacement, dt, &step.displacement, &step.rotation, &extra);
    if (animation)
        fn_710117ab64(animation, true, &g_unk_7172a090e8.field_0x20);

    if (self->push.time > 1.1920929e-07f) {
        Vector3& full = reinterpret_cast<Vector3&>(step.full_displacement);
        Vector3& displacement = reinterpret_cast<Vector3&>(step.displacement);
        full = self->push.Apply(full, dt);
        displacement = self->push.Apply(displacement, dt);
        self->push.time = self->push.time - dt;
    }

    UnkTrackQuery query = {CCharClassGrabAddRootMotionTrack::refl_GetClass(), nullptr, -1.0f};
    if (actor->animation && fn_710117b08c(actor->animation, &query)) {
        CVector3D motion = Motion_l13e080(query.result);
        if (actor->ai)
            AdjustRootMotion_l13e080(actor->ai, &motion);
        const f32 facing = Sign_l13e080(actor->xform.GetMatrix().m[2]);
        const f32 rate = 1.0f / (query.result->end - query.result->start);
        CVector3D moved = Scaled_l13e080(rate, Scaled_l13e080(g_unk_7101647568, motion)) * dt;
        moved.x *= facing;
        step.full_displacement.x += moved.x;
        step.full_displacement.y += moved.y;
        step.full_displacement.z += moved.z;
        step.displacement.x += moved.x;
        step.displacement.y += moved.y;
        step.displacement.z += moved.z;
    }

    fn_7100978c24(reinterpret_cast<UnkMoveBody_l9698f8*>(&step), const_cast<CVector3D*>(&g_unk_710164cfe8),
                  const_cast<CVector3D*>(&g_unk_710164cfe8), -1.0f);
    CGrabComponent_ProbeTargetColliderPosition(reinterpret_cast<CGrabComponent*>(self), &step.end,
                                               reinterpret_cast<UnkGrabTarget_l13cf3c*>(actor), &step.start,
                                               reinterpret_cast<const Vector3*>(&step.full_displacement),
                                               reinterpret_cast<const Vector3*>(&step.displacement), dt);
    fn_7100978f18(&step, actor);
}
