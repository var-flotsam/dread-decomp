// CFakePhysicsMovement's unit (tools/tu_map.py unit 2687): the movement's update: sums the forces of the step into
// the acceleration and velocity, moves the owner or bounces it off what it hits, and turns it (towards its rest
// angles once it has bounced enough).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkVtableList.h"
#include "base/math/Vector3.h"
#include "game/CMovementComponent.h"
#include "game/UnkTU54.h"
#include "game/UnkVec3fOps.h"
#include "game/UnkXformNode.h"
#include "types.h"

#include <algorithm>

using base::math::Vector3;

extern "C" int rand();

struct UnkPhysicsOwner_l0cf564 {
    u8 pad_0x0[0x38];
    Transform xform;  // 0x38
    u8 pad_0x94[0x37c - 0x94];
    f32 radius;  // 0x37c
    u8 pad_0x380[0x30];
    bool moved;  // 0x3b0
    u8 pad_0x3b1[0xf];
    bool turned;  // 0x3c0

    void SetPosition(const Vector3& position) {
        xform.SetTranslation(position);
        moved = true;
    }
    void SetAngle(const Vector3& angle) {
        xform.SetAngle(angle);
        turned = true;
    }
};
static_assert(__builtin_offsetof(UnkPhysicsOwner_l0cf564, turned) == 0x3c0, "layout");

inline Vector3& operator+=(Vector3& v, const Vector3& o) {
    v.x += o.x;
    v.y += o.y;
    v.z += o.z;
    return v;
}

// A force acting for one step.
struct UnkForceNode_l0cf564 {
    Vector3 force;
    UnkForceNode_l0cf564* next;  // 0x10
};

struct UnkForceList_l0cf564 : base::UnkVtableList<UnkForceNode_l0cf564> {
    void Add(const Vector3& force) {
        auto* node = static_cast<UnkForceNode_l0cf564*>(allocator->Allocate(sizeof(UnkForceNode_l0cf564), 8, flags));
        if (node) {
            node->force = force;
            node->next = nullptr;
            PushBackTailFirst(node);
        }
    }

    Vector3 Sum() const {
        Vector3 total(0.0f, 0.0f, 0.0f);
        for (const UnkForceNode_l0cf564* node = head; node; node = node->next)
            total += node->force;
        return total;
    }
};

struct UnkFakePhysicsMovement_l0cf564;
struct UnkFakePhysicsVtable_l0cf564 {
    u8 pad_0x0[0x290];
    bool (*come_to_rest)(UnkFakePhysicsMovement_l0cf564* self);  // 0x290
    bool (*find_hit)(UnkFakePhysicsMovement_l0cf564* self, f32 dt, Vector3* point, Vector3* normal);  // 0x298
    void (*expire)(UnkFakePhysicsMovement_l0cf564* self);  // 0x2a0
};

struct UnkFakePhysicsMovement_l0cf564 {
    UnkFakePhysicsVtable_l0cf564* vtable;
    u8 pad_0x8[0x28];
    UnkPhysicsOwner_l0cf564* owner;  // 0x30
    u8 pad_0x38[0x84 - 0x38];
    Vector3 position;  // 0x84
    Vector3 angle;     // 0x90
    u8 pad_0x9c[0x231 - 0x9c];
    bool active;  // 0x231
    u8 pad_0x232[2];
    f32 delay;  // 0x234
    UnkForceList_l0cf564 forces;  // 0x238
    f32 time_scale;  // 0x268
    Vector3 gravity;  // 0x26c
    bool has_gravity;  // 0x278
    u8 pad_0x279[3];
    f32 mass;  // 0x27c
    Vector3 acceleration;  // 0x280
    Vector3 velocity;  // 0x28c
    f32 max_speed;  // 0x298: none when negative
    f32 restitution;  // 0x29c
    s32 max_bounces;  // 0x2a0
    s32 bounces;  // 0x2a4
    bool settles;  // 0x2a8
    bool rests_x;
    bool rests_y;
    bool rests_z;
    Vector3 rest_angle;  // 0x2ac
    bool spins_with_speed;  // 0x2b8
    u8 pad_0x2b9[3];
    Vector3 spin;  // 0x2bc
    Vector3 direction;  // 0x2c8
    Vector3 angles;  // 0x2d4
    Vector3 angle_step;  // 0x2e0
    bool steps_angles;  // 0x2ec
    bool can_bounce;  // 0x2ed
    u8 pad_0x2ee[2];
    f32 lifetime;  // 0x2f0
    f32 time;  // 0x2f4
};
static_assert(__builtin_offsetof(UnkFakePhysicsMovement_l0cf564, forces.head) == 0x248, "layout");
static_assert(__builtin_offsetof(UnkFakePhysicsMovement_l0cf564, time) == 0x2f4, "layout");

// A random number in [lo, hi].
static inline f32 RandRange(f32 lo, f32 hi) {
    f32 t = (f32)((f64)(rand() & 0x7fff) * (1.0 / 32767.0));
    return lo + (hi - lo) * t;
}

inline Vector3 operator/(const Vector3& v, f32 s) { return v * (1.0f / s); }

void fn_71010cf564(UnkFakePhysicsMovement_l0cf564* self, f32 dt) {
    fn_71010d1b60(reinterpret_cast<UnkSteeringMovement_ovb0023*>(self), dt);
    dt *= self->time_scale;
    self->time += dt;
    if (self->lifetime > 0.0f && self->time > self->lifetime) {
        self->vtable->expire(self);
        return;
    }

    self->angle = self->owner->xform.GetAngle();
    self->position = self->owner->xform.GetTranslation();
    if (self->delay > 0.0f)
        self->delay -= dt;
    if (!self->active || self->delay > 0.0f)
        return;

    if (self->has_gravity)
        self->forces.Add(self->gravity * self->mass);
    self->acceleration = self->forces.Sum() / self->mass;
    self->velocity += self->acceleration * dt;
    if (self->max_speed >= 0.0f && Length(self->velocity) > self->max_speed)
        self->velocity = Normalized(self->velocity) * self->max_speed;

    Vector3 point(0.0f, 0.0f, 0.0f);
    Vector3 normal(0.0f, 0.0f, 0.0f);
    if (self->vtable->find_hit(self, dt, &point, &normal)) {
        if (normal.y > 0.8f)
            ++self->bounces;
        if (self->bounces > self->max_bounces) {
            if (self->vtable->come_to_rest(self))
                return;
            self->forces.Clear();
        } else {
            self->forces.Clear();
        }
        if (self->can_bounce) {
            Vector3 weight = self->gravity * self->mass;
            Vector3 dir = Normalized(self->velocity + normal * (Dot(self->velocity, normal) * -2.0f));
            f32 strength = Length(self->velocity * -self->restitution * self->mass * (1.0f / dt));
            strength = std::min(RandRange(400000.0f, 500000.0f), strength);
            Vector3 force = weight + Normalized(dir) * strength;
            self->owner->SetPosition(point + normal * self->owner->radius);
            self->acceleration = force / self->mass;
            self->velocity = self->acceleration * dt;
        }
    } else {
        self->owner->SetPosition(self->owner->xform.GetTranslation() + self->velocity * dt);
        self->forces.Clear();
    }

    Vector3 spun;
    if (self->settles && self->bounces > self->max_bounces / 2) {
        self->owner->radius = 4.0f;
        Vector3 angle = self->owner->xform.GetAngle();
        if (self->rests_x)
            angle.x = self->rest_angle.x;
        if (self->rests_y)
            angle.y = self->rest_angle.y;
        if (self->rests_z)
            angle.z = self->rest_angle.z;
        self->owner->SetAngle(angle);
    } else if (self->steps_angles) {
        self->angles += self->angle_step;
        self->angles = WrapAngles3ToPi(&self->angles);
        self->owner->SetAngle(self->angles);
    } else {
        spun = self->owner->xform.GetAngle();
        f32 speed = 1.0f;
        if (self->spins_with_speed)
            speed = Length(self->velocity);
        f32 turn = dt * speed;
        spun.x += turn * self->spin.x;
        spun.y += turn * self->spin.y;
        spun.z += turn * self->spin.z;
        spun = WrapAngles3ToPi(&spun);
        Vector3 angle = spun;
        self->owner->SetAngle(angle);
    }
}
