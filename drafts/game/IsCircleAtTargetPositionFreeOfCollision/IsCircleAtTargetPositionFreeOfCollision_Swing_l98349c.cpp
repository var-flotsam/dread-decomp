// Unit 1454 (tools/tu_map.py): one step of the pull towards the grapple point. It turns the target to face the point
// while it is far to the side, asks the state machine at +0x30 for state 3 once the target is within reach, and
// otherwise hands the movement the parameters of the current state.
// Inferred names, layouts and comments are unchecked unless marked.
#include <math.h>

#include "base/UnkUpdatedStateMachine.h"
#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "game/CSamusGrappleMovementState.h"
#include "game/UnkTU1450.h"
#include "game/UnkTarget_b0248.h"
#include "game/UnkTurnTarget_l983970.h"
#include "types.h"

struct UnkGrappleTunable_l98349c {
    u8 pad_0x0[0x28];
    u32 field_0x28;  // the bits of a distance, handed on as they are; so is field_0x2c
    u32 field_0x2c;
    u8 pad_0x30[0x34 - 0x30];
    f32 field_0x34;
    f32 field_0x38;
    f32 field_0x3c;
    u8 pad_0x40[0x50 - 0x40];
    f32 field_0x50;
    u8 pad_0x54[0x60 - 0x54];
    f32 field_0x60;
    f32 field_0x64;
    u8 pad_0x68[0x70 - 0x68];
    f32 field_0x70;
    f32 field_0x74;
};

static inline const UnkGrappleTunable_l98349c& GrappleTunable() {
    return reinterpret_cast<const UnkGrappleTunable_l98349c&>(g_tunable_samus_grapple_movement_state);
}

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

// The movement's parameters: the second is a friction, the third the distance to keep.
struct UnkParams_l98349c {
    f32 field_0x0;
    f32 field_0x4;
    f32 distance;
    f32 field_0xc;
    f32 field_0x10;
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
    void* target;
};

struct UnkGrapple_l98349c {
    u8 pad_0x0[0x8];
    UnkTarget_l98349c* link;
    u8 pad_0x10[0x30 - 0x10];
    UnkStates_l98349c states;  // 0x30
    u8 pad_0xe0[0x3d8 - 0xe0];
    s32 mode;
    u8 pad_0x3dc[0x3f0 - 0x3dc];
    bool field_0x3f0;
};
static_assert(__builtin_offsetof(UnkGrapple_l98349c, field_0x3f0) == 0x3f0, "layout");

struct UnkParams_l983e00;
bool fn_710099c184(void* object, UnkTurnTarget_l983970* target);
void fn_710099c364(void* object, UnkTurnTarget_l983970* target, const UnkParams_l983e00& params, bool flag);

static inline UnkStickState_l98349c ReadStick(const UnkStick_l98349c* stick) {
    UnkStickState_l98349c state = {0, 0.0f, 0};
    if (stick) {
        state.x = stick->x;
        if (stick->y < -0.5f)
            state.direction = 2;
        else if (stick->y > 0.5f)
            state.direction = 1;
    }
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

void fn_710098349c(UnkGrapple_l98349c* self, UnkTurnTarget_l983970* target) {
    void* object = self->link ? self->link->target : nullptr;
    UnkTarget_b0248* point =
        reinterpret_cast<UnkTarget_b0248*>(fn_710097f1e0(reinterpret_cast<UnkUnit1452_b56*>(self)));
    const bool blocked = fn_710099c184(object, target);
    const UnkStick_l98349c* stick = reinterpret_cast<UnkLink_l98349c*>(
                                        fn_710097f198(reinterpret_cast<UnkSmBase_b60*>(self)))->owner->stick;
    const UnkStickState_l98349c state = ReadStick(stick);

    const UnkGrappleTunable_l98349c& tunable = GrappleTunable();
    const u32 stateId = self->states.CurrentId();
    const s32 mode = self->mode;
    UnkParams_l98349c params = {};
    const u32 pull_distance = tunable.field_0x28;
    const u32 other_distance = tunable.field_0x2c;
    reinterpret_cast<u32&>(params.distance) = mode == 1 ? pull_distance : other_distance;
    switch (stateId) {
        case 2:
            params.field_0x10 = tunable.field_0x34;
            params.field_0x0 = tunable.field_0x38;
            params.field_0x4 = tunable.field_0x3c;
            params.field_0xc = tunable.field_0x50;
            break;
        case 3:
            params.field_0x0 = tunable.field_0x74;
            params.field_0xc = tunable.field_0x50;
            switch (mode) {
                case 1:
                    params.field_0x4 = tunable.field_0x60;
                    break;
                case 2:
                    params.field_0x4 = tunable.field_0x64;
                    break;
            }
            params.field_0x10 = tunable.field_0x70;
            break;
    }

    base::math::CVector2D offset;
    PlaneOffset(&offset, point->vf_0x188(), PositionOf(target));

    if (fabsf(PositionOf(target).x - point->vf_0x188().x) >= 50.0f) {
        const f32 side = (offset.x > 0.0f) - (offset.x < 0.0f);
        base::math::Matrix44 rotation = fn_7100983970(target, side, true);
        base::math::Matrix44 result = fn_71000127c8(target->matrix, rotation);
        base::math::CopyMatrix(&target->matrix, result);
    }

    const f32 distance = sqrtf(offset.x * offset.x + offset.y * offset.y);
    const bool out_of_reach = !(distance < params.distance + 50.0f);
    if (!(blocked | out_of_reach)) {
        self->states.RequestState(3);
    } else {
        const s32 current_mode = self->mode;
        if (distance < params.distance + 100.0f && fabsf(state.x) < 0.35f && state.direction == 1 &&
            current_mode == 2 && CanChangeMode(self, point, PositionOf(target)))
            self->mode = 1;
        fn_710099c364(object, target, reinterpret_cast<const UnkParams_l983e00&>(params), !blocked);
    }
}
