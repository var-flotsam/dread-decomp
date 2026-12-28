// UnkTU1428 (CMorphBallMovement's unit): the ball's contact handler (the base one is fn_71009778e8). Runs
// the contact query and tells the owner's ability part; then, unless the contact is let through, tests the
// ball's box ahead along its move and removes from the velocity (at +0x2c) its component into the contact
// normal.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>
#include "base/math/CVector.h"
#include "base/math/CVectorOps.h"
#include "game/CCharacterMovement.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;

struct CAbilityComponent;
struct UnkMovementOwner_b45a3;
bool fn_71010dca80(UnkMovementOwner_b45a3* self, const void* arg);
void fn_71002fded4(CAbilityComponent* self, void* a1, void* a2, void* a3, void* a4, void* a5, void* a6);

struct UnkSlideContact_l94d310 {
    u8 pad_0x0[0x14];
    CVector3D point;   // 0x14
    CVector3D normal;  // 0x20
};

struct UnkSlideHit_l94d310 {
    u8 pad_0x0[0x2c];
    CVector3D normal;  // 0x2c
    u8 pad_0x38[0x48 - 0x38];
};
static_assert(sizeof(UnkSlideHit_l94d310) == 0x48, "UnkSlideHit_l94d310 layout");

struct UnkSlideHits_l94d310 {
    UnkSlideHit_l94d310* data;
    u64 count;
};

struct UnkSlideFrom_l94d310 {
    u32 field_0x0;
    CVector3D position;  // 0x4
    u8 pad_0x10[0x28 - 0x10];
    f32 speed;  // 0x28
};

struct UnkSlidePath_l94d310 {
    u8 pad_0x0[0x50];
    CVector3D direction;  // 0x50
};

struct UnkSlideState_l94d310 {
    u8 pad_0x0[0x2c];
    CVector3D velocity;  // 0x2c
    CVector3D position;  // 0x38
};

struct UnkSlideBounds_l94d310 {
    CVector3D min;
    CVector3D max;

    UnkSlideBounds_l94d310(const UnkSlideBounds_l94d310& other);
};

struct UnkSlideShape_l94d310 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual u32 vf_0x18();
    virtual void vf_0x20();
    virtual UnkSlideBounds_l94d310 vf_0x28(void* transform);  // the box around the shape

    u8 transform[0x40];  // 0x8
};

struct UnkSlideBody_l94d310 {
    u8 pad_0x0[0x158];
    UnkSlideShape_l94d310* shape;  // 0x158
};

struct UnkSlideOwner_l94d310 {
    u8 pad_0x0[0x2e0];
    CAbilityComponent* ability;  // 0x2e0
    u8 pad_0x2e8[0x37c - 0x2e8];
    f32 radius;  // 0x37c
};

struct UnkSlideMovement_l94d310 {
    u8 pad_0x0[0x30];
    UnkSlideOwner_l94d310* owner;  // 0x30
    u8 pad_0x38[0x3b8 - 0x38];
    UnkSlideBody_l94d310* body;           // 0x3b8
    UnkSlideBody_l94d310* body_override;  // 0x3c0
    u8 pad_0x3c8[0x3f8 - 0x3c8];
    u8 field_0x3f8;

    UnkSlideBody_l94d310* Body() const { return body_override ? body_override : body; }
    UnkSlideShape_l94d310* Shape() const {
        UnkSlideBody_l94d310* used = Body();
        return used ? used->shape : nullptr;
    }
};
static_assert(__builtin_offsetof(UnkSlideMovement_l94d310, field_0x3f8) == 0x3f8, "UnkSlideMovement_l94d310 layout");

// The morph ball tunables (g_tunable_morph_ball_movement), as this handler reads them.
struct UnkBallTunable_l9459b8;
extern UnkBallTunable_l9459b8 g_tunable_morph_ball_movement;
struct UnkSlideTunable_l94d310 {
    u8 pad_0x0[0x48];
    f32 slow_reach;  // 0x48
    f32 fast_reach;  // 0x4c
    f32 fast_speed;  // 0x50
    f32 edge_reach;  // 0x54
};

// Tests a box moved along `direction`; fills `hits`.
bool fn_71010d8854(const CVector2D* centre, const CVector2D* half, const CVector2D* direction,
                   UnkSlideContact_l94d310* contact, UnkSlideHits_l94d310* hits, u64* out, f32 reach, f32 scale);

u32 fn_710094d310(UnkSlideMovement_l94d310* self, UnkSlideContact_l94d310* contact, UnkSlideHits_l94d310* hits, void* b,
                  UnkSlideFrom_l94d310* from, UnkSlidePath_l94d310* path, UnkSlideState_l94d310* state) {
    bool passes = fn_71010dca80(reinterpret_cast<UnkMovementOwner_b45a3*>(self), contact);
    fn_710097762c(reinterpret_cast<UnkContact_l9778e8*>(contact), b, from, path,
                  reinterpret_cast<UnkMoveState_l9778e8*>(state), &self->field_0x3f8);
    if (CAbilityComponent* ability = self->owner->ability)
        fn_71002fded4(ability, contact, b, from, path, state, &self->field_0x3f8);

    CVector2D centre;
    UnkSlideShape_l94d310* shape = self->Shape();
    UnkSlideBounds_l94d310 bounds = shape->vf_0x28(shape->transform);
    {
        CVector2D position;
        fn_710007b430(&position, &state->position);
        const CVector2D middle = {(bounds.min.x + bounds.max.x) * 0.5f, (bounds.min.y + bounds.max.y) * 0.5f};
        centre = position + middle;
    }
    const CVector3D extent = (bounds.max - bounds.min) * 0.5f;
    CVector2D half = {extent.x, extent.y};

    const UnkSlideTunable_l94d310& tunable = reinterpret_cast<const UnkSlideTunable_l94d310&>(g_tunable_morph_ball_movement);
    const f32 radius = self->owner->radius;
    const f32 fast_reach = tunable.fast_reach;
    const f32 speed = fabsf(from->speed);
    const f32 fast_speed = tunable.fast_speed;
    const f32 slow_reach = tunable.slow_reach;
    const f32 reach = radius * (speed > fast_speed ? fast_reach : slow_reach);
    u64 unused = 0;
    if (passes)
        return 1;

    CVector2D direction;
    fn_710007b430(&direction, &path->direction);
    bool found = fn_71010d8854(&centre, &half, &direction, contact, hits, &unused, reach, 0.99f);
    if (!(contact->normal.y < 0.0f) && found) {
        if (hits->count != 2)
            return 1;
        // Between two surfaces: slides only when moving out of them, or close to the edge at speed.
        const CVector3D normal = (hits->data[1].normal + hits->data[0].normal) * 0.5f;
        const CVector3D move = contact->point - from->position;
        const f32 out = base::math::Dot(normal, move);
        if (!(out > 0.0f) && speed > fast_speed) {
            if (!(fabsf(move.x) < self->owner->radius * tunable.edge_reach))
                return 1;
        } else if (!(out > 0.0f)) {
            return 1;
        }
    }

    f32 into = base::math::Dot(state->velocity, contact->normal);
    into = !(into < 0.0f) ? into : 0.0f;
    const CVector3D push = contact->normal * into;
    state->velocity.x -= push.x;
    state->velocity.y -= push.y;
    state->velocity.z -= push.z;
    return 1;
}
