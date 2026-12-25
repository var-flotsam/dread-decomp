// CCoreXAIComponent unit (tools/tu_map.py unit 759): steers the movement towards the target at the AI's speed,
// turning by at most the turn limit once the turn delay has passed, and slows down along each axis near the bounds
// of the area; it also plays the volley's timeline on a timer.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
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
#include "types.h"

using base::math::Vector3;
using base::reflection::CClass;
using base::reflection::ReflectedObject;

Vector3 RotateVec3AboutZ(const Vector3& v, f32 angle);

extern const u64 g_unk_7101649bd8;  // the timeline id of the volley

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

struct UnkCoreXCurve_l4da0a0 {
    u8 pad_0x0[0x10];
    const char* modifiers;  // 0x10
    u8 pad_0x18[0x2c];
    s32 uses;  // 0x44

    // The curve's text, counting the use.
    const char* Text() {
        ++uses;
        return modifiers ? modifiers : g_empty_text;
    }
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
    UnkCoreXCurve_l4da0a0* slow_curve;  // 0x538
    u8 pad_0x540[0x4];
    f32 turn_delay;   // 0x544
    f32 volley_time;  // 0x548

    f32 vf_0xb0(UnkCoreXOwner_l4da0a0* owner) {
        return reinterpret_cast<f32 (*)(UnkCoreXParams_l4da0a0*, UnkCoreXOwner_l4da0a0*)>(vtable[0xb0 / 8])(this,
                                                                                                         owner);
    }
};
static_assert(__builtin_offsetof(UnkCoreXParams_l4da0a0, volley_time) == 0x548, "layout");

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

// Two floats copied word by word.
struct UnkCoreXPoint_l4da0a0 {
    f32 x, y;

    UnkCoreXPoint_l4da0a0(const UnkCoreXPoint_l4da0a0& o) {
        reinterpret_cast<a_u32*>(this)[0] = reinterpret_cast<const a_u32*>(&o)[0];
        reinterpret_cast<a_u32*>(this)[1] = reinterpret_cast<const a_u32*>(&o)[1];
    }

    const f32& X() const { return x; }
    const f32& Y() const { return y; }
};

struct UnkCoreXSteer_l4da0a0 {
    UnkCoreXParams_l4da0a0* params;  // 0x0
    UnkCoreXPoint_l4da0a0 min;       // 0x8
    UnkCoreXPoint_l4da0a0 max;       // 0x10
    u8 pad_0x18[0xc];
    s32 state;     // 0x24: 1 waiting to fire, 2 firing
    f32 timer;     // 0x28
    f32 cooldown;  // 0x2c

    // The corners of the area.
    UnkCoreXPoint_l4da0a0 Min() const { return min; }
    UnkCoreXPoint_l4da0a0 Max() const { return max; }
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

static inline f32 Clamp(f32 v, f32 lo, f32 hi) {
    return v <= lo ? lo : (!(v >= hi) ? v : hi);
}

static inline Vector3 Negated(const Vector3& v) {
    return Vector3(-v.x, -v.y, -v.z);
}

static inline Vector3 Cross(const Vector3& a, const Vector3& b) {
    return Vector3(a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x);
}

static inline f32 Dot(const Vector3& a, const Vector3& b) {
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

static inline f32 InvLength(const Vector3& v) {
    return 1.0f / (sqrtf(v.x * v.x + v.y * v.y + v.z * v.z) + 0.0001f);
}

static inline f32 Gap(const f32& a, const f32& b) {
    return fabsf(a - b);
}

static inline s32 Sign(f32 v) {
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
    f32 w = fn_7100076020(1.0f - Clamp(t, 0.0f, 1.0f), s->params->slow_curve->Text());
    return Lerp(speed, s->params->slow_speed, w);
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
    void* effects = self->owner->field_0x280;
    UnkTimelineComponent* timeline = self->owner->timeline;
    UnkCoreXSteer_l4da0a0* s = &self->steer;
    bool ready = movement && life && enemy;
    if (!ready || !effects || !timeline || life->state == 2)
        return;

    fn_71003ae15c(reinterpret_cast<UnkBossAI_l3ae15c*>(self), dt);
    if (s->cooldown > 0.0f)
        s->cooldown -= dt;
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
        if (s->timer >= s->params->volley_time) {
            u64 id = 0x35870cc1063a1052;
            if (fn_7100a2be94(timeline, &id))
                fn_7100a2b7b8(timeline, &g_unk_7101649bd8);
            s->state = 0;
        }
        break;
    }

    f32 speed = s->params->vf_0xb0(self->owner);
    f32 vx = movement->velocity.x;
    f32 vy = movement->velocity.y;
    f32 vz = movement->velocity.z;
    f32 inv = 1.0f / (sqrtf(vx * vx + vy * vy + vz * vz) + 0.0001f);
    const Vector3 heading(vx * inv, vy * inv, vz * inv);
    Vector3 turned = heading;

    UnkActor* target = fn_7100d7c990(reinterpret_cast<UnkActor*>(self->owner));
    UnkCoreXOwner_l4da0a0* owner = self->owner;
    Vector3 to(target->field_0x44 - owner->x, target->field_0x54 - owner->y, target->field_0x64 - owner->z);
    inv = InvLength(to);
    Vector3 change(speed * (to.x * inv) - vx, speed * (to.y * inv) - vy, speed * (to.z * inv) - vz);
    inv = InvLength(change);
    Vector3 dir(inv * change.x, inv * change.y, inv * change.z);

    f32 accel = s->params->accel;
    if (limits_turn) {
        f32 angle = acosf(Clamp(Dot(dir, heading), -1.0f, 1.0f));
        f32 max_turn = s->params->max_turn * 3.141592653589793 / 180.0;
        if (angle > max_turn) {
            const Vector3 up(0.0f, 0.0f, 1.0f);
            f32 turn = Dot(dir, Cross(heading, Negated(up))) < 0.0f ? -max_turn : max_turn;
            Vector3 limited = RotateVec3AboutZ(turned, turn);
            accel = s->params->turn_accel;
            dir.x = limited.x;
            dir.y = limited.y;
            dir.z = 0.0f;
        }
    }

    const Vector3 wanted(vx + dir.x * accel * dt, vy + dir.y * accel * dt, vz + dir.z * accel * dt);
    Vector3 next = wanted;
    f32 radius = fn_7100977b20(movement);

    s32 side = Sign(wanted.x);
    f32 gap = Gap(side > 0 ? UnkCoreXPoint_l4da0a0(s->max).x : UnkCoreXPoint_l4da0a0(s->min).x,
self->owner->Position().x);
    f32 limit = SpeedNearBound(s, speed, radius, gap);
    f32 along = wanted.x * side;
    next.x = (along < limit ? along : limit) * side;

    side = Sign(wanted.y);
    gap = Gap(side > 0 ? UnkCoreXPoint_l4da0a0(s->max).y : UnkCoreXPoint_l4da0a0(s->min).y,
self->owner->Position().y);
    limit = SpeedNearBound(s, speed, radius, gap);
    along = wanted.y * side;
    next.y = (along < limit ? along : limit) * side;

    next.z = 0.0f;
    fn_71010d08d4(reinterpret_cast<UnkMovement_71010d08d4*>(movement),
                  reinterpret_cast<const UnkMovementVec_71010d08d4*>(&next), true);
}
