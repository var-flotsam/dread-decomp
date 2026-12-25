// CBombMovement's unit (tools/tu_map.py unit 1610): the bomb's update. Moves the owner by its velocity, spins
// it, runs the arm timer and the two charge ramps, explodes once the lifetime is up, and orbits the owner
// around a followed shape as that shape turns.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>
#include "base/global/CStrId.h"
#include "base/math/Matrix44.h"
#include "game/CMovementComponent.h"
#include "game/UnkBroadphaseObject.h"
#include "game/UnkCollisionRecord.h"
#include "game/UnkTU341.h"
#include "game/UnkVec3fOps.h"
#include "game/UnkXformNode.h"
#include "game/logic/collision/CCollider.h"
#include "types.h"

struct UnkBombOwner_laaa1a0 {
    u8 pad_0x0[0x38];
    Transform xform;  // 0x38
    u8 pad_0x94[0x2a0 - 0x94];
    UnkCollisionContainer* collision;  // 0x2a0
    u8 pad_0x2a8[0x3b0 - 0x2a8];
    bool position_dirty;  // 0x3b0
    u8 pad_0x3b1[0x3c0 - 0x3b1];
    bool rotation_dirty;  // 0x3c0

    base::math::Vector3 GetPosition() const { return xform.GetTranslation(); }
    void SetPosition(const base::math::Vector3& v) {
        xform.SetTranslation(v);
        position_dirty = true;
    }
    base::math::Vector3 GetRotation() { return xform.GetAngle(); }
    void SetRotation(const base::math::Vector3& v) {
        xform.SetAngle(v);
        rotation_dirty = true;
    }
};
static_assert(__builtin_offsetof(UnkBombOwner_laaa1a0, rotation_dirty) == 0x3c0, "layout");

struct UnkBombFollow_laaa1a0 {
    u8 pad_0x0[0x10];
    UnkShape* shape;  // 0x10
};

struct UnkBombMovement_laaa1a0;

struct UnkBombMovementV_laaa1a0 {
    u8 pad_0x0[0x2e0];
    f32 (*vf_0x2e0)(UnkBombMovement_laaa1a0* self);
    f32 (*vf_0x2e8)(UnkBombMovement_laaa1a0* self);
    void (*vf_0x2f0)(UnkBombMovement_laaa1a0* self);
    void (*vf_0x2f8)(UnkBombMovement_laaa1a0* self, u32 id, const base::math::Vector3* pos, void* arg, u32 a, bool b, u32 c,
                     bool d, f32 value);
};

struct UnkBombMovement_laaa1a0 {
    const UnkBombMovementV_laaa1a0* vt;
    u8 pad_0x8[0x28];
    UnkBombOwner_laaa1a0* owner;  // 0x30
    u8 pad_0x38[0x1d8 - 0x38];
    base::math::Vector3 velocity;  // 0x1d8
    u8 pad_0x1e4[0x488 - 0x1e4];
    bool armed;        // 0x488
    f32 charge;        // 0x48c
    f32 power;         // 0x490
    f32 arm_timer;     // 0x494
    f32 elapsed;       // 0x498
    f32 spin;          // 0x49c
    UnkBombFollow_laaa1a0* follow;  // 0x4a0
    f32 follow_angle;  // 0x4a8
};
static_assert(__builtin_offsetof(UnkBombMovement_laaa1a0, follow_angle) == 0x4a8, "layout");

struct UnkBombTunables_laaa1a0 {
    u8 pad_0x0[0x24];
    f32 arm_delay;   // 0x24
    f32 max_charge;  // 0x28
    u8 pad_0x2c[0x4];
    f32 ramp_time;   // 0x30
};

extern UnkBombTunables_laaa1a0 g_tunable_bomb_movement;
__attribute__((visibility("hidden"))) extern base::global::CStrId g_unk_7172753b40;

void fn_7100ac77c4(UnkBombMovement_laaa1a0* self);

static inline bool IsNearZero(f32 v) {
    return v - 0.00001f <= 0.0f && v + 0.00001f >= 0.0f;
}

void fn_7100aaa1a0(UnkBombMovement_laaa1a0* self, f32 dt) {
    fn_71010d1b60(reinterpret_cast<UnkSteeringMovement_ovb0023*>(self), dt);

    if (!IsNearZero(self->velocity.x) || !IsNearZero(self->velocity.y) || !IsNearZero(self->velocity.z))
        self->owner->SetPosition(self->owner->GetPosition() + self->velocity * dt);

    if (!IsNearZero(self->spin)) {
        base::math::Vector3 rotation = self->owner->GetRotation();
        base::math::Vector3 turn(0.0f, 0.0f, self->spin * dt);
        self->owner->SetRotation(rotation + turn);
    }

    UnkBombTunables_laaa1a0* tunables = &g_tunable_bomb_movement;
    if (self->armed) {
        self->arm_timer = tunables->arm_delay;
    } else {
        f32 prev = self->arm_timer;
        self->arm_timer += dt;
        if (prev < tunables->arm_delay && self->arm_timer >= tunables->arm_delay) {
            self->arm_timer = tunables->arm_delay;
            self->vt->vf_0x2f0(self);
        }
    }

    if (self->armed) {
        self->elapsed += dt;
        if (self->power < self->vt->vf_0x2e8(self)) {
            self->power += self->vt->vf_0x2e8(self) * dt / tunables->ramp_time;
            if (self->power >= self->vt->vf_0x2e8(self))
                self->power = self->vt->vf_0x2e8(self);
            base::math::Vector3 pos = self->owner->GetPosition();
            self->vt->vf_0x2f8(self, 0x20, &pos, nullptr, 0x2b8, true, 0x2b0, true, self->power);
        }

        f32 charge = self->charge;
        f32 max_charge = tunables->max_charge;
        if (charge < max_charge) {
            charge += max_charge * dt / tunables->ramp_time;
            self->charge = charge;
            if (charge >= max_charge) {
                self->charge = max_charge;
                UnkCollisionContainer* collision = self->owner->collision;
                if (collision) {
                    UnkCollisionObject* object = fn_71008640a4(collision, &g_unk_7172753b40);
                    if (object)
                        fn_7100d35a98(reinterpret_cast<UnkEntry*>(object), false);
                }
            }
            fn_7100ac77c4(self);
            base::math::Vector3 pos = self->owner->GetPosition();
            self->vt->vf_0x2f8(self, 0x81480, &pos, nullptr, 0x2b8, true, 0x2b0, true, self->charge);
        }

        if (self->elapsed >= self->vt->vf_0x2e0(self))
            fn_7100232c68(self->owner);
    }

    UnkBombFollow_laaa1a0* follow = self->follow;
    if (follow && follow->shape) {
        base::math::Matrix44 m = fn_7100d36a2c(follow->shape);
        f32 angle = atan2f(m.m[5], m.m[1]);
        f32 prev = self->follow_angle;
        self->follow_angle = angle;
        f32 cx = m.m[3];
        f32 cy = m.m[7];
        UnkBombOwner_laaa1a0* owner = self->owner;
        base::math::Vector3 offset(owner->xform.m[0][3] - cx, owner->xform.m[1][3] - cy, 0.0f);
        f32 dist = Length(offset);
        f32 turn = angle - prev;
        base::math::Vector3 dir = Normalized(offset);
        turn += atan2f(dir.y, dir.x);
        f32 c = cosf(turn);
        f32 s = sinf(turn);
        owner = self->owner;
        owner->xform.m[0][3] = cx + dist * c;
        owner->xform.m[1][3] = cy + dist * s;
        owner->position_dirty = true;
    }
}
