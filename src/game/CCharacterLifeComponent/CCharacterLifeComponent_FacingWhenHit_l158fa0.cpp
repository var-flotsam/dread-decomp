// CCharacterLifeComponent's unit (tools/tu_map.py unit 2713): the angles an actor turns to when it is hit. Starts
// from the owner's angles; a forced side, the attacker's movement or position, or the owner's own facing then
// picks a yaw of plus or minus a quarter turn.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/math/Matrix44.h"
#include "base/reflection/UnkReflStatics.h"
#include "game/UnkSluggerPos.h"
#include "game/UnkTU2702.h"
#include "game/UnkXformNode.h"
#include "types.h"

using base::math::Vector3;

struct UnkRefl_fn_710032df00;
template <>
base::reflection::ReflectedObject* base::reflection::refl_FindTyped<UnkRefl_fn_710032df00>(void*);

// What answers an actor's +0x1f8: its +0x290 is a position along x.
struct UnkLifePlacement_l158fa0 {
    u8 pad_0x0[0x290];
    f32 x;
};

struct UnkLifeOwnMovement_l158fa0 {
    u8 pad_0x0[0x10c];
    f32 speed;
};

// The attacker's "MOVEMENT" component.
struct UnkLifeMovement_l158fa0 {
    u8 pad_0x0[0x11c];
    f32 speed;
};

struct UnkLifeActor_l158fa0 {
    u8 pad_0x0[0x38];
    Transform xform;
    u8 pad_0x94[0x1f0 - 0x94];
    UnkLifeOwnMovement_l158fa0* movement;  // 0x1f0
    UnkLifePlacement_l158fa0* placement;   // 0x1f8
};

struct UnkLifeAttacker_l158fa0 {
    u8 pad_0x0[0x44];
    f32 x;  // translation x
    u8 pad_0x48[0x1f8 - 0x48];
    UnkLifePlacement_l158fa0* placement;  // 0x1f8
    u8 pad_0x200[0x240 - 0x200];
    void* ai;  // 0x240

    f32 PositionX() const {
        const f32* position = &x;
        if (placement)
            position = &placement->x;
        return *position;
    }
};

struct UnkLifeSource_l158fa0 {
    u8 pad_0x0[0x10];
    UnkLifeAttacker_l158fa0* actor;
};

// A box whose bounds are brought up to date (vf_0x98) while its flag at +0x60 is set.
struct UnkLifeBox_l158fa0 {
    void** vtable;
    u8 pad_0x8[0x38];
    f32 min_x;  // 0x40
    f32 pad_0x44;
    f32 max_x;  // 0x48
    u8 pad_0x4c[0x14];
    bool dirty;  // 0x60

    void vf_0x98() { reinterpret_cast<void (*)(UnkLifeBox_l158fa0*)>(vtable[0x98 / 8])(this); }
    f32 CenterX() {
        if (dirty)
            vf_0x98();
        return (min_x + max_x) * 0.5f;
    }
};

struct UnkLifeHit_l158fa0;
typedef void (*UnkLifeFacingCallback_l158fa0)(void* context, UnkLifeActor_l158fa0* owner, UnkLifeHit_l158fa0* hit,
                                              Vector3* angles);

struct UnkLifeHit_l158fa0 {
    u8 pad_0x0[0x8];
    UnkLifeSource_l158fa0* source;  // 0x8
    u8 pad_0x10[0x15];
    bool use_box;  // 0x25
    u8 pad_0x26[0x12];
    void* context;                           // 0x38
    UnkLifeFacingCallback_l158fa0 callback;  // 0x40
    u8 pad_0x48;
    bool forced;      // 0x49
    f32 forced_side;  // 0x4c
    u8 pad_0x50[0x48];
    UnkLifeBox_l158fa0* box;  // 0x98

    UnkLifeAttacker_l158fa0* Attacker() const { return source ? source->actor : nullptr; }
};

struct UnkLifeComponent_l158fa0 {
    u8 pad_0x0[0x30];
    UnkLifeActor_l158fa0* owner;
};

static const f32 kQuarterTurn = 1.5707964f;

static inline f32 Sign_l158fa0(f32 v) {
    return (f32)((s32)(v > 0.0f) - (s32)(v < 0.0f));
}

// Turns to a quarter turn about y: clockwise when `clockwise`, else counter-clockwise.
static inline void Face_l158fa0(Vector3& angles, bool clockwise) {
    if (clockwise)
        angles = Vector3(0.0f, -kQuarterTurn, 0.0f);
    else
        angles = Vector3(0.0f, kQuarterTurn, 0.0f);
}

// Turns away from the motion of an attacker that is faster than the actor or comes the other way; whether it did.
static inline bool FaceMotion_l158fa0(Vector3& angles, const UnkLifeMovement_l158fa0& attacker_movement,
                                      f32 attacker_speed, const UnkLifeOwnMovement_l158fa0* own_movement,
                                      f32 own_speed) {
    if (!own_movement || attacker_speed == 0.0f)
        return false;
    if (own_speed == 0.0f || Sign_l158fa0(own_speed) != Sign_l158fa0(attacker_speed) ||
        fabsf(attacker_speed) > fabsf(own_speed)) {
        Face_l158fa0(angles, attacker_movement.speed > 0.0f);
        return true;
    }
    return false;
}

struct UnkPlayerLife_l167aec;
struct UnkHit_l167aec;

Vector3 fn_7101158fa0(UnkPlayerLife_l167aec* life, UnkHit_l167aec* hit_info) {
    auto* self = reinterpret_cast<UnkLifeComponent_l158fa0*>(life);
    auto* hit = reinterpret_cast<UnkLifeHit_l158fa0*>(hit_info);
    Vector3 result = self->owner->xform.GetAngle();
    if (hit->forced) {
        Face_l158fa0(result, hit->forced_side > 0.0f);
        return result;
    }

    if (!hit->Attacker()) {
        // No attacker: face along the owner's own x axis.
        const base::math::Matrix44& m = self->owner->xform.GetMatrix();
        const Vector3 forward(m.m[2], m.m[6], m.m[10]);
        f32 side = forward.x * 1.0f + forward.y * 0.0f + forward.z * 0.0f;
        Face_l158fa0(result, !(side > 0.0f));
        return result;
    }

    auto* attacker_movement = reinterpret_cast<UnkLifeMovement_l158fa0*>(
        base::reflection::refl_FindTyped<UnkRefl_fn_710032df00>(hit->source->actor));
    UnkLifeOwnMovement_l158fa0* own_movement = self->owner->movement;
    f32 own_speed = own_movement->speed;
    f32 attacker_speed = attacker_movement ? attacker_movement->speed : 0.0f;
    UnkLifeAttacker_l158fa0* attacker = hit->Attacker();
    if (attacker_movement && attacker &&
        FaceMotion_l158fa0(result, *attacker_movement, attacker_speed, own_movement, own_speed))
        return result;
    if (!attacker)
        return result;

    // Face the attacker's side.
    f32 attacker_x = attacker->PositionX();
    if (attacker->ai)
        attacker_x = fn_71011008a8(attacker->ai, 1).x;
    if (hit->use_box && hit->box)
        attacker_x = hit->box->CenterX();
    result = Vector3(0.0f, -kQuarterTurn, 0.0f);
    if (self->owner->placement->x < attacker_x)
        result.y = kQuarterTurn;
    if (hit->callback)
        hit->callback(hit->context, self->owner, hit, &result);
    return result;
}
