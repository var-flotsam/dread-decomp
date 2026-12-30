// build-flags: debug-info
// behaviortree::CXParasiteGoToPointAction (unit 1095): its update. Steers the X parasite owner toward the
// current target point with a speed-limited, turn-limited velocity kept in the AI component, and returns
// 2 (running), 5 (arrived) or 6 (failed).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/global/CRntVector.h"
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/UnkActor.h"
#include "game/UnkTU83.h"
#include "game/UnkVec3_cs.h"
#include "game/UnkVec3fOps.h"
#include "types.h"

using base::math::Vector3;

struct UnkGoToPoint_l6e2b9c;
bool fn_71006e2b9c(UnkGoToPoint_l6e2b9c* self);

struct UnkXParasiteAI_l6e2e6c : base::reflection::ReflectedObject {
    u8 pad_0x8[0x146f0 - 0x8];
    Vector3 velocity;  // 0x146f0
};

// The actor's byte behind the part game/UnkActor.h declares.
struct UnkActorView_l6e2e6c {
    u8 pad_0x0[0x3b0];
    bool field_0x3b0;
};

struct UnkGoToPoint_l6e2e6c {
    u8 pad_0x0[0x18];
    UnkActor* owner;  // 0x18
    u8 pad_0x20[0x20];
    u8 field_0x40;
    u8 pad_0x41[3];
    Vector3 target;  // 0x44
    Vector3 dir;     // 0x50
    f32 maxSpeed;     // 0x5c
    f32 accel;        // 0x60
    f32 accelNear;    // 0x64
    f32 radius;       // 0x68
    f32 accelBack;    // 0x6c
    bool turning;     // 0x70
    u8 pad_0x71[3];
    f32 maxTurn;      // 0x74 (degrees)
    base::global::CRntVector<Vector3> path;  // 0x78
};

static inline Vector3 Pos_l6e2e6c(const UnkActor* a) {
    return Vector3(a->field_0x44, a->field_0x54, a->field_0x64);
}

// s times v, the scalar first as the original multiplies it.
inline Vector3 Scaled_l6e2e6c(f32 s, const Vector3& v) {
    return Vector3(s * v.x, s * v.y, s * v.z);
}

// v between low and high.
static inline f32 Clamp_l6e2e6c(f32 v, f32 low, f32 high) {
    if (v <= low)
        return low;
    return !(v >= high) ? v : high;
}

// From `from` at 0 to `to` at 1.
static inline f32 Blend_l6e2e6c(f32 from, f32 to, f32 t) {
    if (t >= 1.0f)
        return to;
    if (t < 0.0f)
        return from;
    return to * t + from * (1.0f - t);
}

// Brings v to length one, in place.
inline void Normalize_l6e2e6c(Vector3& v) {
    const f32 inverse = InvLengthEps(v);
    v.x *= inverse;
    v.y *= inverse;
    v.z *= inverse;
}

u32 fn_71006e2e6c(UnkGoToPoint_l6e2e6c* self, f32 dt) {
    UnkXParasiteAI_l6e2e6c* ai = static_cast<UnkXParasiteAI_l6e2e6c*>(
        static_cast<base::reflection::ReflectedObject*>(self->owner->field_0x240));
    if (!ai || !fn_710009d50c(ai->refl_GetDynamicClass(), fn_71006e5f28()))
        return 6;
    if (self->path.count == 0 && !fn_71006e2b9c(reinterpret_cast<UnkGoToPoint_l6e2b9c*>(self)))
        return 6;

    // The velocity wanted: towards the target, slower inside the radius on the last leg.
    Vector3 away = self->target - Pos_l6e2e6c(self->owner);
    f32 near = Clamp_l6e2e6c(Length(away) / self->radius, 0.0f, 1.0f);
    f32 blend = Blend_l6e2e6c(self->path.count == 0 ? 0.1f : 1.0f, 1.0f, near);
    Vector3 way = Normalized(away);
    Vector3 wanted = Scaled_l6e2e6c(blend, Scaled_l6e2e6c(self->maxSpeed, way));

    Vector3 current(ai->velocity.x, ai->velocity.y, ai->velocity.z);
    Vector3 change = wanted - current;
    Vector3 push(0.0f, 0.0f, 0.0f);
    if (!(LengthSq(change) < 100.0f))
        push = Normalized(change);
    Vector3 heading = Normalized(current);

    f32 accel = self->accel;
    if (self->field_0x40 && self->path.count == 0 && blend < 1.0f) {
        accel = self->accelNear;
        self->turning = false;
    } else if (Dot(wanted, heading) <= 0.0f) {
        accel = self->accelBack;
    }
    if (self->turning) {
        // Push at most maxTurn degrees off the way it is going.
        f32 angle = acosf(Clamp_l6e2e6c(Dot(push, heading), -1.0f, 1.0f));
        f32 limit = self->maxTurn * 3.14159265358979323846 / 180.0;
        if (angle > limit) {
            f32 side = Dot(push, Cross(heading, -Vector3(0.0f, 0.0f, 1.0f)));
            Vector3 turned = RotateVec3AboutZ(heading, side < 0.0f ? -limit : limit);
            push = Vector3(turned.x, turned.y, 0.0f);
        }
    }

    Vector3 next = current + Scaled_l6e2e6c(accel, push) * dt;
    if (Length(next) > self->maxSpeed) {
        Normalize_l6e2e6c(next);
        next = Scaled_l6e2e6c(self->maxSpeed, next);
    }
    ai->velocity = next;

    Vector3 from = Pos_l6e2e6c(self->owner);
    Vector3 pos = next * dt + from;
    self->owner->vf_0xd0(&pos, true);

    Vector3 rest = self->target - Pos_l6e2e6c(self->owner);
    if (!(LengthSq(rest) <= 400.0f) && !(Dot(rest, self->dir) < 0.0f))
        return 2;

    if (self->path.count != 0) {
        self->target = *reinterpret_cast<Vector3*>(fn_71000cc374(&self->path, 0));
        if (self->path.count != 0) {
            // The later points move down; the array is read again after each copy.
            Vector3* points = self->path.data;
            for (u64 i = 0; i < self->path.count - 1; ++i) {
                points[i] = points[i + 1];
                points = self->path.data;
            }
            self->path.count = self->path.count - 1;
        }
        self->dir = self->target - Pos_l6e2e6c(self->owner);
        return 2;
    }
    if (self->field_0x40) {
        ai->velocity = Vector3(0.0f, 0.0f, 0.0f);
        UnkActor* actor = self->owner;
        const Vector3 at = self->target;
        actor->field_0x44 = at.x;
        actor->field_0x54 = at.y;
        actor->field_0x64 = at.z;
        reinterpret_cast<UnkActorView_l6e2e6c*>(actor)->field_0x3b0 = true;
    }
    return 5;
}
