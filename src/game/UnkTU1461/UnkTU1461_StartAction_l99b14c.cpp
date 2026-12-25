// CSamusGrappleMovementState's unit (tools/tu_map.py, unit 1461): starts the grapple's action and works out the
// turn that is left to do over it, from where the action's own motion ends to the wanted angles. False when the
// action can't start.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "game/ActionInsertRequest.h"
#include "game/CAnimationComponent.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkStruct_71007142e8.h"
#include "game/UnkTU1141.h"
#include "game/UnkTU54.h"
#include "game/UnkTimeline.h"
#include "game/UnkXformNode.h"
#include "types.h"

using base::math::Matrix44;
using base::math::Vector3;

struct UnkMotionAction;
struct UnkMovementState_l978740;
struct UnkActor1449;

// What this file reads of the action (UnkMotionAction).
struct UnkMotionAction_l99b14c {
    u8 pad_0x0[0x10];
    UnkTimeline* timeline;  // 0x10
};

// Adds to the motion the action's own between the two ratios of its length, for the wanted parts.
void fn_7100c9714c(UnkMotionAction* self, void* target, const u32* flags, f32 from_ratio, f32 to_ratio);

// What this file reads of the movement state (UnkMovementState_l978740).
struct UnkMovementState_l99b14c {
    u8 pad_0x0[0x78];
    Matrix44 matrix;    // 0x78
    Transform initial;  // 0xb8
};

struct UnkGrappleOwner_l99b14c {
    u8 pad_0x0[0x220];
    UnkAnimationComponent* animation;  // 0x220
};

struct UnkGrappleMovement_l99b14c {
    u8 pad_0x0[0x30];
    UnkGrappleOwner_l99b14c* owner;  // 0x30
};

struct UnkGrappleLink_l99b14c {
    u8 pad_0x0[0x8];
    UnkGrappleMovement_l99b14c* movement;  // 0x8
};

// What this file uses of the grapple movement (UnkActor1449).
struct UnkGrappleActor_l99b14c {
    u8 pad_0x0[0x8];
    UnkGrappleLink_l99b14c* link;  // 0x8
    u8 pad_0x10[0xb20 - 0x10];
    Matrix44 turn;   // 0xb20: what is left to turn
    f32 turn_time;   // 0xb60
    f32 time_left;   // 0xb64
};

// The matrix with its translation column cleared.
static inline Matrix44 WithoutTranslation(const Matrix44& world) {
    Matrix44 rotation;
    rotation.m[0] = world.m[0];
    rotation.m[1] = world.m[1];
    rotation.m[2] = world.m[2];
    rotation.m[4] = world.m[4];
    rotation.m[5] = world.m[5];
    rotation.m[6] = world.m[6];
    rotation.m[8] = world.m[8];
    rotation.m[9] = world.m[9];
    rotation.m[10] = world.m[10];
    rotation.m[12] = world.m[12];
    rotation.m[13] = world.m[13];
    rotation.m[14] = world.m[14];
    rotation.m[15] = world.m[15];
    rotation.m[3] = 0.0f;
    rotation.m[7] = 0.0f;
    rotation.m[11] = 0.0f;
    return rotation;
}

// The transform of a matrix alone: the angles and the scale are derived on first use.
static inline Transform TransformOf(const Matrix44& matrix) {
    Transform transform;
    base::math::CopyMatrix(reinterpret_cast<Matrix44*>(transform.m), matrix);
    transform.angle.x = 0.0f;
    transform.angle.y = 0.0f;
    transform.angle.z = 0.0f;
    transform.scale.x = 0.0f;
    transform.scale.y = 0.0f;
    transform.scale.z = 0.0f;
    transform.flags = 8;
    return transform;
}

static inline void AddWholeMotion(UnkMotionAction_l99b14c* action, UnkStruct_71007142e8* motion, u32 wanted_parts) {
    alignas(8) u32 wanted = wanted_parts;
    fn_7100c9714c(reinterpret_cast<UnkMotionAction*>(action), motion, &wanted, 0.0f, 1.0f);
}

static inline void Turn(Transform& transform, const Matrix44& rotation) {
    transform = TransformOf(fn_71000127c8(transform.GetMatrix(), rotation));
}

bool fn_710099b14c(UnkActor1449* actor, const ActionInsertRequest& request, const UnkMovementState_l978740& state,
                   const Vector3& angles, f32 time) {
    auto* self = reinterpret_cast<UnkGrappleActor_l99b14c*>(actor);
    const auto& movement = reinterpret_cast<const UnkMovementState_l99b14c&>(state);
    constexpr u64 kTrack = 0xf4061ff25a2163d6;

    UnkAnimationComponent* animation = self->link->movement->owner->animation;
    if (!animation || !CAnimationComponent_SendActionRequestRecordToTrack(
                          reinterpret_cast<UnkStruct_7101176ea8*>(animation),
                          reinterpret_cast<const UnkRequest_7101176ea8*>(&request), kTrack))
        return false;

    UnkMotionAction_l99b14c* action =
        reinterpret_cast<UnkMotionAction_l99b14c*>(fn_710070d500(CAnimationComponent_FindTrackByNameHash(animation, kTrack)));
    UnkTimeline* timeline = action->timeline;
    if (timeline && (timeline->flags & 3)) {
        // Without a time, the turn takes as long as the action.
        if (!(time >= 0.0f))
            time = timeline->last_frame + 0.01f;
        self->turn_time = time;
        if (time > 0.0f) {
            Matrix44 start =
                fn_71000127c8(WithoutTranslation(fn_710002614c(reinterpret_cast<const Matrix44*>(&movement.initial))),
                              movement.matrix);
            Transform end = TransformOf(start);
            const Matrix44* end_matrix = reinterpret_cast<const Matrix44*>(&end);

            // What the animation already turns by...
            alignas(8) u32 rotation_bits = 4;
            if (fn_7101179cbc(reinterpret_cast<UnkAnimMaskHolder_b47a3*>(animation), &rotation_bits)) {
                UnkStruct_71007142e8 motion;
                fn_71007142e8(&motion);
                fn_7101179d08(animation, &motion, &g_unk_717270ebf0);
                Turn(end, WithoutTranslation(motion.xform.GetMatrix()));
            }

            // ...and what the action will.
            UnkStruct_71007142e8 motion;
            fn_71007142e8(&motion);
            AddWholeMotion(action, &motion, 4);
            Turn(end, WithoutTranslation(motion.xform.GetMatrix()));

            Matrix44 target = fn_7100078fc8(angles);
            base::math::CopyMatrix(&self->turn, fn_71000127c8(fn_7100078314(&fn_710002614c(end_matrix)), target));
        }
    } else {
        self->turn_time = 0.0f;
    }
    self->time_left = self->turn_time;
    return true;
}
