// Unit 1454 (tools/tu_map.py): one step of the pull towards the grapple point. It turns the target to face the point
// while it is far to the side, asks the state machine at +0x30 for state 3 once the target is within reach, and
// otherwise hands the movement the parameters of the current state.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/UnkUpdatedStateMachine.h"
#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "game/CSamusGrappleMovementState.h"
#include "game/UnkTU1450.h"
#include "game/UnkTU1461.h"
#include "game/UnkTarget_b0248.h"
#include "game/UnkTurnTarget_l983970.h"
#include "reflected/CSamusGrappleMovementState/CTunableSamusGrappleMovementState.h"
#include "types.h"

using CSamusGrappleMovementState::CTunableSamusGrappleMovementState;

struct UnkGrappleState_l97d168;
struct UnkMoveData_l97d168;
bool fn_710099c184(UnkGrappleState_l97d168* self, UnkMoveData_l97d168* data);

struct UnkStick_l98349c {
    u8 pad_0x0[0x9ec];
    f32 x;
    f32 y;
};

struct UnkInputOwner_l98349c {
    u8 pad_0x0[0x1d8];
    UnkStick_l98349c* stick;
};

struct UnkLink_l98349c {
    u8 pad_0x0[0x30];
    UnkInputOwner_l98349c* owner;
};

// The start of the turn target: its transform, whose translation is its position.
struct UnkTargetStart_l98349c {
    f32 delta;
    base::math::Matrix44 transform;  // 0x4
};

struct UnkStickState_l98349c {
    s32 direction;
    f32 x;
    s32 fired;
};

// The movement's parameters.
struct UnkParams_l98349c {
    f32 accel;
    f32 friction;
    f32 distance;     // the distance to keep
    f32 arrive_time;
    f32 max_speed;
};

struct UnkStates_l98349c : base::UnkUpdatedStateMachine<base::UnkUpdatedState, 3, 4> {
    u32 CurrentId() const { return current ? current->id : 4; }

    void RequestState(u32 id) {
        pending = id;
        if (!busy)
            ApplyPending();
    }
};

struct UnkTarget_l98349c {
    u8 pad_0x0[0x8];
    UnkGrappleState_l97d168* target;
};

struct UnkGrapple_l98349c {
    u8 pad_0x0[0x8];
    UnkTarget_l98349c* link;
    u8 pad_0x10[0x30 - 0x10];
    UnkStates_l98349c states;  // 0x30
    u8 pad_0xe0[0x3d8 - 0xe0];
    s32 mode;  // 1 for a short grapple, 2 for a long one
    u8 pad_0x3dc[0x3f0 - 0x3dc];
    bool field_0x3f0;
};
static_assert(__builtin_offsetof(UnkGrapple_l98349c, field_0x3f0) == 0x3f0, "layout");

static inline UnkStickState_l98349c ReadStick(const UnkStick_l98349c* stick) {
    UnkStickState_l98349c state;
    state.x = 0.0f;
    state.fired = 0;
    if (stick) {
        state.x = stick->x;
        if (stick->y < -0.5f) {
            state.direction = 2;
            return state;
        }
        if (stick->y > 0.5f) {
            state.direction = 1;
            return state;
        }
    }
    state.direction = 0;
    return state;
}

static inline base::math::Vector3 PositionOf(const UnkTurnTarget_l983970* target) {
    const base::math::Matrix44& transform = reinterpret_cast<const UnkTargetStart_l98349c*>(target)->transform;
    return base::math::Vector3(transform.m[3], transform.m[7], transform.m[11]);
}

// The offset between two positions in the plane.
static inline void PlaneOffset(base::math::CVector2D* out, const base::math::Vector3& to,
                               const base::math::Vector3& from) {
    base::math::CVector3D offset = {to.x - from.x, to.y - from.y, to.z - from.z};
    fn_710007b430(out, &offset);
}

// Whether the grapple point is less than 100 to the side of `from` and nothing keeps the grapple's mode.
static inline bool CanChangeMode(const UnkGrapple_l98349c* self, UnkTarget_b0248* point,
                                 const base::math::Vector3& from) {
    if (self->field_0x3f0)
        return false;
    base::math::CVector2D offset;
    PlaneOffset(&offset, point->vf_0x188(), from);
    return fabsf(offset.x) < 100.0f;
}

static inline UnkParams_l98349c ParamsOf(u32 state_id, s32 mode) {
    const CTunableSamusGrappleMovementState& tunable = g_tunable_samus_grapple_movement_state;
    UnkParams_l98349c params = {};
    const f32& swing_distance = mode == 1 ? tunable.fGrappleSwingShortDistance : tunable.fGrappleSwingLongDistance;
    params.distance = swing_distance;
    switch (state_id) {
        case 2:
            params.max_speed = tunable.fGoingToGrappleMaxSpeed;
            params.accel = tunable.fGoingToSwingGrappleAccel;
            params.friction = tunable.fGoingToSwingGrapplePerpendicularFriction;
            params.arrive_time = tunable.fSwingGoingToGrappleArriveDesiredTime;
            break;
        case 3:
            params.accel = tunable.fSwingGrappleDirAccel;
            params.arrive_time = tunable.fSwingGoingToGrappleArriveDesiredTime;
            switch (mode) {
                case 1:
                    params.friction = tunable.fSwingShortPerpendicularFriction;
                    break;
                case 2:
                    params.friction = tunable.fSwingLongPerpendicularFriction;
                    break;
            }
            params.max_speed = tunable.fSwingGrappleDirMaxSpeed;
            break;
    }
    return params;
}

void fn_710098349c(UnkGrapple_l98349c* self, UnkTurnTarget_l983970* target) {
    UnkGrappleState_l97d168* object = self->link ? self->link->target : nullptr;
    UnkTarget_b0248* point =
        reinterpret_cast<UnkTarget_b0248*>(fn_710097f1e0(reinterpret_cast<UnkUnit1452_b56*>(self)));
    const bool blocked = fn_710099c184(object, reinterpret_cast<UnkMoveData_l97d168*>(target));
    const UnkStick_l98349c* stick = reinterpret_cast<UnkLink_l98349c*>(
                                        fn_710097f198(reinterpret_cast<UnkSmBase_b60*>(self)))->owner->stick;
    const UnkStickState_l98349c state = ReadStick(stick);
    const f32 stick_x = state.x;
    const UnkParams_l98349c params = ParamsOf(self->states.CurrentId(), self->mode);

    base::math::CVector2D offset;
    PlaneOffset(&offset, point->vf_0x188(), PositionOf(target));

    if (fabsf(PositionOf(target).x - point->vf_0x188().x) >= 50.0f) {
        const f32 side = (offset.x > 0.0f) - (offset.x < 0.0f);
        base::math::Matrix44 rotation = fn_7100983970(target, side, true);
        base::math::Matrix44 result = fn_71000127c8(target->matrix, rotation);
        base::math::CopyMatrix(&target->matrix, result);
    }

    const f32 distance = sqrtf(offset.x * offset.x + offset.y * offset.y);
    if (distance < params.distance + 50.0f && !blocked) {
        self->states.RequestState(3);
    } else {
        if (self->mode == 2 && state.direction == 1 && fabsf(stick_x) < 0.35f && distance < params.distance + 100.0f &&
            CanChangeMode(self, point, PositionOf(target)))
            self->mode = 1;
        fn_710099c364(object, target, reinterpret_cast<const UnkParams_l983e00&>(params), !blocked);
    }
}
