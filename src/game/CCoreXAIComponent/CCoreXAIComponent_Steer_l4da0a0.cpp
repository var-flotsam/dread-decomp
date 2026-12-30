// build-flags: debug-info
// CCoreXAIComponent unit (tools/tu_map.py unit 759): steers the movement towards the target at the AI's speed,
// turning by at most the turn limit once the turn delay has passed, and slows down along each axis near the bounds
// of the area; it also plays a timeline on a timer.
#include <math.h>

#include "base/global/CStrId.h"
#include "base/global/timeline/TLayers.h"
#include "base/math/CVector.h"
#include "base/math/Vector3.h"
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CBossAIComponent.h"
#include "game/CCharacterMovement.h"
#include "game/CMovementComponent.h"
#include "game/UnkActor.h"
#include "game/UnkFanBombList_ovb0122.h"
#include "game/UnkTU53.h"
#include "game/UnkTimelineCalls.h"
#include "game/UnkTimelineComponent.h"
#include "game/UnkVec3fOps.h"
#include "types.h"

using base::math::Vector3;
using base::reflection::CClass;
using base::reflection::ReflectedObject;

extern const u64 g_unk_7101649bd8;  // a timeline id

// A component slot: the reflected component at +0x10.
struct UnkCoreXSlot_l4da0a0 {
    u8 pad_0x0[0x10];
    ReflectedObject* component;  // 0x10
};

// The registered movements fn_7100aba0a8 lists.
struct UnkCoreXSlotList_l4da0a0 {
    UnkCoreXSlot_l4da0a0** items;
    u32 count;

    UnkCoreXSlot_l4da0a0** begin() { return items; }
    UnkCoreXSlot_l4da0a0** end() { return items + count; }
};

struct UnkCoreXLife_l4da0a0 {
    u8 pad_0x0[0x10];
    ReflectedObject* char_class;  // 0x10
    u8 pad_0x18[0x58];
    s32 state;  // 0x70
};

struct UnkCoreXOwner_l4da0a0;

struct UnkCoreXParams_l4da0a0 {
    void** vtable;
    u8 pad_0x8[0x51c];
    f32 accel;                          // 0x524
    f32 turn_accel;                     // 0x528
    f32 max_turn;                       // 0x52c, degrees
    f32 slow_distance;                  // 0x530
    f32 slow_speed;                     // 0x534
    base::global::CStrId slow_curve;    // 0x538
    u8 pad_0x540[0x4];
    f32 turn_delay;   // 0x544
    f32 field_0x548;  // 0x548

    f32 vf_0xb0(UnkCoreXOwner_l4da0a0* owner) {
        return reinterpret_cast<f32 (*)(UnkCoreXParams_l4da0a0*, UnkCoreXOwner_l4da0a0*)>(vtable[0xb0 / 8])(this,
                                                                                                         owner);
    }
};
static_assert(__builtin_offsetof(UnkCoreXParams_l4da0a0, field_0x548) == 0x548, "layout");

struct UnkCoreXMovement_l4da0a0 {
    u8 pad_0x0[0x1d8];
    Vector3 velocity;  // 0x1d8
};

struct UnkCoreXOwner_l4da0a0 {
    u8 pad_0x0[0x44];
    f32 x;  // 0x44
    u8 pad_0x48[0xc];
    f32 y;  // 0x54
    u8 pad_0x58[0xc];
    f32 z;  // 0x64
    u8 pad_0x68[0x168];
    UnkCoreXLife_l4da0a0* life;  // 0x1d0
    u8 pad_0x1d8[0x40];
    UnkCoreXMovement_l4da0a0* movement;  // 0x218
    u8 pad_0x220[0x60];
    void* field_0x280;
    u8 pad_0x288[0x60];
    UnkTimelineComponent* timeline;  // 0x2e8

    Vector3 Position() const { return Vector3(x, y, z); }
};
static_assert(__builtin_offsetof(UnkCoreXOwner_l4da0a0, timeline) == 0x2e8, "layout");

struct UnkCoreXPoint_l4da0a0 {
    u32 x, y;

    UnkCoreXPoint_l4da0a0(const u32& x_, const u32& y_) {
        x = x_;
        y = y_;
    }
    UnkCoreXPoint_l4da0a0(const UnkCoreXPoint_l4da0a0& o) : x(o.x), y(o.y) {}
    f32 X() const { return *reinterpret_cast<const f32*>(&x); }
    f32 Y() const { return *reinterpret_cast<const f32*>(&y); }
    const UnkCoreXPoint_l4da0a0& Self() const { return *this; }
};

struct UnkCoreXSteer_l4da0a0 {
    UnkCoreXParams_l4da0a0* params;  // 0x0
    UnkCoreXPoint_l4da0a0 min;       // 0x8
    UnkCoreXPoint_l4da0a0 max;       // 0x10
    u8 pad_0x18[0xc];
    s32 state;     // 0x24
    f32 timer;     // 0x28
    f32 field_0x2c;  // 0x2c

    // The corners of the area.
    UnkCoreXPoint_l4da0a0 Min() const { return UnkCoreXPoint_l4da0a0(min.x, min.y); }
    UnkCoreXPoint_l4da0a0 Max() const { return UnkCoreXPoint_l4da0a0(max.x, max.y); }
};

struct UnkCoreXAI_l4da0a0 {
    u8 pad_0x0[0x30];
    UnkCoreXOwner_l4da0a0* owner;  // 0x30
    u8 pad_0x38[0x14968];
    UnkCoreXSteer_l4da0a0 steer;  // 0x149a0
};
static_assert(__builtin_offsetof(UnkCoreXAI_l4da0a0, steer) == 0x149a0, "layout");

// Whether the object is of the class `Type` answers.
template <const CClass* (*Type)()>
static inline bool Is_l4da0a0(ReflectedObject* object) {
    return object && fn_710009d50c(object->refl_GetDynamicClass(), Type());
}

static inline Vector3 Scaled(const Vector3& v, f32 s) {
    Vector3 r;
    r.x = v.x * s;
    r.y = v.y * s;
    r.z = v.z * s;
    return r;
}

static inline Vector3 ScaledToUnit(const Vector3& v) {
    return Scaled(v, InvLengthEps(v));
}

static inline f32 Clamp(f32 v, f32 lo, f32 hi) {
    return v <= lo ? lo : (!(v >= hi) ? v : hi);
}

static inline Vector3 ActorPosition(const UnkActor* actor) {
    return Vector3(actor->field_0x44, actor->field_0x54, actor->field_0x64);
}

static inline f32 GapX(const UnkCoreXPoint_l4da0a0& a0, const f32& b) {
    const UnkCoreXPoint_l4da0a0 a = a0;
    return fabsf(a.X() - b);
}

static inline f32 GapY(const UnkCoreXPoint_l4da0a0& a0, const f32& b) {
    const UnkCoreXPoint_l4da0a0 a = a0;
    return fabsf(a.Y() - b);
}

static inline f32 Sign(f32 v) {
    return (v > 0.0f) - (v < 0.0f);
}

static inline f32 Lerp(f32 a, f32 b, f32 t) {
    if (t >= 1.0f)
        return b;
    if (t < 0.0f)
        return a;
    return a * (1.0f - t) + t * b;
}

// The speed allowed at `distance` from the bound: the AI's speed far from it, down to the slow speed
// at it, along the slow curve.
static inline f32 SpeedNearBound(UnkCoreXSteer_l4da0a0* s, f32 speed, f32 radius, f32 distance) {
    f32 t = (distance - radius) / ((radius + s->params->slow_distance) - radius);
    f32 w = fn_7100076020(1.0f - Clamp(t, 0.0f, 1.0f), s->params->slow_curve.Text());
    return Lerp(speed, s->params->slow_speed, w);
}

// `v` with its size along `side` cut to `limit`.
static inline f32 Limited(f32 v, f32 side, f32 limit) {
    f32 along = v * side;
    return (along < limit ? along : limit) * side;
}

// Whether a lock-on missile is still about.
static inline bool HasLockOnMissile() {
    for (UnkCoreXSlot_l4da0a0* slot : *reinterpret_cast<UnkCoreXSlotList_l4da0a0*>(fn_7100aba0a8())) {
        if (slot && Is_l4da0a0<fn_7100ab5d80>(slot->component))
            return true;
    }
    return false;
}

void fn_71004da0a0(UnkCoreXAI_l4da0a0* self, f32 dt) {
    UnkCoreXMovement_l4da0a0* movement = self->owner->movement;
    UnkCoreXLife_l4da0a0* life = self->owner->life;
    bool enemy = life && Is_l4da0a0<fn_71008b3b04>(life->char_class);
    void* field_0x280 = self->owner->field_0x280;
    UnkTimelineComponent* timeline = self->owner->timeline;
    UnkCoreXSteer_l4da0a0* s = &self->steer;
    bool ready = movement && life && enemy;
    if (!ready || !field_0x280 || !timeline || life->state == 2)
        return;

    fn_71003ae15c(reinterpret_cast<UnkBossAI_l3ae15c*>(self), dt);
    if (s->field_0x2c > 0.0f)
        s->field_0x2c -= dt;
    bool can_turn = s->params->max_turn > 0.0f;
    s->timer += dt;
    bool turn_ready = !(s->timer < s->params->turn_delay);
    bool limits_turn = can_turn && turn_ready;
    switch (s->state) {
    case 1:
        if (s->timer >= 0.2f && !HasLockOnMissile()) {
            alignas(8) u32 layers = base::global::timeline::AllLayers().bits;
            fn_7100a2cb7c(timeline, &g_unk_7101649bd8, &layers, false, -1.0f);
            s->state = 2;
        }
        break;
    case 2:
        if (s->timer >= s->params->field_0x548) {
            u64 id = 0x35870cc1063a1052;
            if (fn_7100a2be94(timeline, &id))
                fn_7100a2b7b8(timeline, &g_unk_7101649bd8);
            s->state = 0;
        }
        break;
    }

    f32 speed = s->params->vf_0xb0(self->owner);
    const Vector3 velocity = movement->velocity;
    const Vector3 heading = Normalized(velocity);

    Vector3 to = ActorPosition(fn_7100d7c990(reinterpret_cast<UnkActor*>(self->owner))) - self->owner->Position();
    Vector3 dir = Normalized(ScaledToUnit(to) * speed - velocity);

    f32 accel = s->params->accel;
    if (limits_turn) {
        f32 angle = acosf(Clamp(Dot(dir, heading), -1.0f, 1.0f));
        f32 max_turn = s->params->max_turn * 3.141592653589793 / 180.0;
        if (angle > max_turn) {
            const Vector3 up(0.0f, 0.0f, 1.0f);
            f32 turn = Dot(Cross(heading, -up), dir) < 0.0f ? -max_turn : max_turn;
            dir = RotateVec3AboutZ(heading, turn);
            dir.z = 0.0f;
            accel = s->params->turn_accel;
        }
    }

    Vector3 next = velocity + dir * accel * dt;
    f32 radius = fn_7100977b20(movement);

    Vector3 limited(0.0f, 0.0f, 0.0f);
    f32 side = Sign(next.x);
    f32 gap = GapX(side > 0.0f ? s->Max().Self() : s->Min().Self(), self->owner->x);
    f32 limit = SpeedNearBound(s, speed, radius, gap);
    limited.x = Limited(next.x, side, limit);
    side = Sign(next.y);
    gap = GapY(side > 0.0f ? s->Max().Self() : s->Min().Self(), self->owner->y);
    limit = SpeedNearBound(s, speed, radius, gap);
    limited.y = Limited(next.y, side, limit);
    next = limited;
    fn_71010d08d4(reinterpret_cast<UnkMovement_71010d08d4*>(movement),
                  reinterpret_cast<const UnkMovementVec_71010d08d4*>(&next), true);
}

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
