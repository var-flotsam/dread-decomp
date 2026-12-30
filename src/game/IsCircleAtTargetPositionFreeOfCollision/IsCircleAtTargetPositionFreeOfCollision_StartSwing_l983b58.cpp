// The grapple beam's swing unit: starts a swing. Gives the grapple state its parameters from the tunable, picks the
// short or the long rope by where the grapple point is, faces Samus to it and starts the state.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "game/UnkTU1450.h"
#include "reflected/CSamusGrappleMovementState/CTunableSamusGrappleMovementState.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;
using base::math::Matrix44;
using base::math::Vector3;

struct UnkActor1449;
bool fn_710099b5b8(UnkActor1449* self, bool face_target);

// Declared with its whole type, unlike in game/CSamusGrappleMovementState.h: the original reads its fields ahead of
// the tests that pick between them.
extern CSamusGrappleMovementState::CTunableSamusGrappleMovementState g_tunable_samus_grapple_movement_state;

struct UnkGrappleState_b65a6;
struct UnkGrappleParams_b65a6;
void CSamusGrappleMovementState_SetParams(UnkGrappleState_b65a6* self, const UnkGrappleParams_b65a6* params);

static inline f32 Sign(f32 v) { return (v > 0.0f) - (v < 0.0f); }

// The grapple state's parameters, as floats.
struct UnkGrappleParams_l983b58 {
    f32 accel;
    f32 friction;
    f32 distance;
    f32 arrive_time;
    f32 max_speed;
};

struct UnkOwner_l983b58 {
    u8 pad_0x0[0x38];
    Matrix44 transform;  // 0x38
};

struct UnkMovement_l983b58 {
    void** vtable;
    u8 pad_0x8[0x28];
    UnkOwner_l983b58* owner;  // 0x30

    void vf_0x208(const CVector3D* direction) {
        reinterpret_cast<void (*)(UnkMovement_l983b58*, const CVector3D*)>(vtable[0x208 / 8])(this, direction);
    }
};
static_assert(__builtin_offsetof(UnkMovement_l983b58, owner) == 0x30, "layout");

struct UnkGrappleState_l983b58 {
    u8 pad_0x0[0x38];
    UnkMovement_l983b58* movement;  // 0x38
};

struct UnkLink_l983b58 {
    u8 pad_0x0[0x8];
    UnkGrappleState_l983b58* state;  // 0x8
};

// The grapple point: vf_0x188 is where it is.
struct UnkGrapplePoint_l983b58 {
    void** vtable;

    Vector3 vf_0x188() {
        return reinterpret_cast<Vector3 (*)(UnkGrapplePoint_l983b58*)>(vtable[0x188 / 8])(this);
    }
};

struct UnkStep_l983b58 {
    u8 pad_0x0[0x10];
    u32 id;  // 0x10
};

struct UnkGrapple_l983b58 {
    u8 pad_0x0[0x8];
    UnkLink_l983b58* link;  // 0x8
    u8 pad_0x10[0x30];
    UnkStep_l983b58* current;  // 0x40
    u8 pad_0x48[0x3d4 - 0x48];
    s32 held_direction;  // 0x3d4
    s32 rope;            // 0x3d8: 1 short, 2 long
    u8 pad_0x3dc[4];
    f32 held_time;  // 0x3e0
    u8 pad_0x3e4[4];
    bool field_0x3e8;
    u8 pad_0x3e9[7];
    bool field_0x3f0;

    u32 CurrentId() const { return current ? current->id : 5; }
};
static_assert(__builtin_offsetof(UnkGrapple_l983b58, field_0x3f0) == 0x3f0, "layout");

// Gives the grapple state its parameters for the step the swing is in.
inline void SetParams_l983b58(const UnkGrapple_l983b58* self, UnkGrappleState_l983b58* state) {
    const CSamusGrappleMovementState::CTunableSamusGrappleMovementState& tunable =
        g_tunable_samus_grapple_movement_state;
    u32 id = self->CurrentId();
    const f32& distance = self->rope == 1 ? tunable.fGrappleSwingShortDistance : tunable.fGrappleSwingLongDistance;
    UnkGrappleParams_l983b58 params = {};
    params.distance = distance;
    switch (id) {
    case 2:
        params.accel = tunable.fGoingToSwingGrappleAccel;
        params.friction = tunable.fGoingToSwingGrapplePerpendicularFriction;
        params.max_speed = tunable.fGoingToGrappleMaxSpeed;
        params.arrive_time = tunable.fSwingGoingToGrappleArriveDesiredTime;
        break;
    case 3:
        params.accel = tunable.fSwingGrappleDirAccel;
        params.arrive_time = tunable.fSwingGoingToGrappleArriveDesiredTime;
        if (self->rope == 1)
            params.friction = tunable.fSwingShortPerpendicularFriction;
        else if (self->rope == 2)
            params.friction = tunable.fSwingLongPerpendicularFriction;
        params.max_speed = tunable.fSwingGrappleDirMaxSpeed;
        break;
    }
    CSamusGrappleMovementState_SetParams(reinterpret_cast<UnkGrappleState_b65a6*>(state),
                                         reinterpret_cast<const UnkGrappleParams_b65a6*>(&params));
}

// The way from `from` to the grapple point, without the depth.
static inline void ToPoint(CVector2D* out, UnkGrapplePoint_l983b58* point, const CVector3D& from) {
    CVector3D delta;
    Vector3 to = point->vf_0x188();
    delta = CVector3D{to.x - from.x, to.y - from.y, to.z - from.z};
    fn_710007b430(out, &delta);
}

// The rope to start with: the short one under a point that is near.
static inline s32 PickRope(const UnkGrapple_l983b58* self, UnkGrapplePoint_l983b58* point, const CVector3D& from,
                           const CVector2D& way) {
    if (self->field_0x3f0)
        return 2;
    CVector2D now;
    ToPoint(&now, point, from);
    if (!(fabsf(now.x) < 100.0f))
        return 2;
    f32 length_sq = way.x * way.x + way.y * way.y;
    f32 reach = g_tunable_samus_grapple_movement_state.fGrappleSwingLongDistance;
    return length_sq < reach * reach ? 1 : 2;
}

// NON_MATCHING(minor): the scratch registers x8 to x11 are numbered differently where the parameters are filled in, and
// one address is taken before a store instead of after it.
void fn_7100983b58(UnkGrapple_l983b58* self) {
    UnkGrappleState_l983b58* state = self->link->state;
    UnkMovement_l983b58* movement = state->movement;
    UnkOwner_l983b58* owner = movement->owner;
    UnkGrapplePoint_l983b58* point =
        reinterpret_cast<UnkGrapplePoint_l983b58*>(fn_710097f1e0(reinterpret_cast<UnkUnit1452_b56*>(self)));

    SetParams_l983b58(self, state);

    CVector3D position = {owner->transform.m[3], owner->transform.m[7], owner->transform.m[11]};
    self->held_direction = 0;
    self->held_time = g_tunable_samus_grapple_movement_state.fSwingInputDesiredDistanceTime;
    self->field_0x3f0 = true;
    CVector2D way;
    ToPoint(&way, point, position);
    self->rope = PickRope(self, point, position, way);
    self->field_0x3e8 = false;

    // Right under the point Samus keeps the way faced.
    bool away = fabsf(position.x - point->vf_0x188().x) >= 50.0f;
    f32 x = way.x;
    if (!away)
        x = fn_710002614c(&owner->transform).m[2];
    CVector3D direction = {Sign(x), 0.0f, 0.0f};
    movement->vf_0x208(&direction);
    fn_710099b5b8(reinterpret_cast<UnkActor1449*>(state), true);
}
