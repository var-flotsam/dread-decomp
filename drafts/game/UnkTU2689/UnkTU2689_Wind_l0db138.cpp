// UnkTU2689 (CPlayerMovement's unit): fn_71010db138 applies the game manager's active pull (a point at +0x144
// with a wind direction at +0x160) to a movement: it damps the movement's speeds, pushes both velocities toward
// the point, probes the way ahead and bounces or slows the velocities. Names and layouts are placeholders.
#include <math.h>
#include "base/global/CRntVector.h"
#include "game/UnkGameManager.h"
#include "game/UnkQueryBox.h"
#include "game/UnkTU2509.h"
#include "game/UnkTU365.h"
#include "game/logic/collision/UnkShapeQuery_d56604.h"
#include "types.h"

struct UnkWorld;
struct UnkShape_7100d56604;
UnkFlags_d56604 fn_7100d56604(UnkWorld* self, const UnkQueryBox* box, UnkShape_7100d56604* shape, const UnkMtx34* xf, void* arg, u32 arg2);
extern void* g_unk_7101a23080[];

static inline UnkShapeTester_A5_b68* Tester() {
    UnkShapeTester_A5_b68* t = g_unk_71726a47a0;
    if (!t) {
        t = static_cast<UnkShapeTester_A5_b68*>(AllocateObject(8, 0x3f));
        fn_7100d5134c(t);
        g_unk_71726a47a0 = t;
    }
    return t;
}

struct UnkVec3_l0db138 {
    f32 x, y, z;
};

// The game manager's pull, as this function reads it.
struct UnkPull_l0db138 {
    u8 pad_0x0[0x13c];
    bool active;  // 0x13c
    f32 time;     // 0x140
    UnkVec3_l0db138 center;  // 0x144
    f32 strength;            // 0x150
    f32 strength_rate;       // 0x154
    f32 max_strength;        // 0x158
    f32 duration;            // 0x15c
    UnkVec3_l0db138 wind;    // 0x160
    u8 pad_0x16c[0x4];
    UnkShape_7100d56604* probe_shape;  // 0x170
};
static_assert(__builtin_offsetof(UnkPull_l0db138, probe_shape) == 0x170, "UnkPull_l0db138 layout");

struct UnkPullOwner_l0db138 {
    u8 pad_0x0[0x44];
    f32 x;  // 0x44
    u8 pad_0x48[0xc];
    f32 y;  // 0x54
    u8 pad_0x58[0xc];
    f32 z;  // 0x64
};

struct UnkPullMovement_l0db138 {
    u8 pad_0x0[0x30];
    UnkPullOwner_l0db138* owner;  // 0x30
    u8 pad_0x38[0xd4];
    UnkVec3_l0db138 field_0x10c;
    u8 pad_0x118[0xc0];
    UnkVec3_l0db138 field_0x1d8;
    UnkVec3_l0db138 field_0x1e4;
};
static_assert(__builtin_offsetof(UnkPullMovement_l0db138, field_0x1d8) == 0x1d8, "UnkPullMovement_l0db138 layout");

struct UnkPullVelocity_l0db138 {
    u8 pad_0x0[0x60];
    UnkVec3_l0db138 velocity;  // 0x60
    UnkVec3_l0db138 field_0x6c;
};

// What the probe found: the first contact point, if any.
struct UnkPullProbe_l0db138 {
    void** vtable;
    s32 field_0x8;
    UnkVec3_l0db138 point;  // 0xc
    u32 field_0x18[8];
    bool found;  // 0x38
    UnkVec3_l0db138 from;  // 0x3c
    u64 field_0x48;

    UnkPullProbe_l0db138(f32 x, f32 y, f32 z)
        : vtable(g_unk_7101a23080 + 2), field_0x8(-1), point(), field_0x18(), found(false), from{x, y, z},
          field_0x48(0) {}
};

struct UnkPullBox_l0db138 {
    f32 min_x, min_y, max_x, max_y;
    f32 size_x, size_y;
};

struct UnkPullTransform_l0db138 {
    f32 m[16];
};

static inline const f32& Max(const f32& a, const f32& b) {
    return a > b ? a : b;
}

static inline f32 Lerp(f32 a, f32 b, f32 t) {
    return a + (b - a) * t;
}

void fn_71010db138(UnkPullMovement_l0db138* self, UnkPullVelocity_l0db138* vel, f32 dt) {
    UnkPull_l0db138* pull = reinterpret_cast<UnkPull_l0db138*>(g_unk_7101d47310);
    if (!pull->active)
        return;

    f32 time = pull->time;
    f32 duration = pull->duration;
    f32 fade = 1.0f - time / duration;
    f32 no_fade = 0.0f;
    UnkPullOwner_l0db138* owner = self->owner;
    f32 to_x = pull->center.x - owner->x;
    f32 to_y = pull->center.y - owner->y;
    f32 to_z = pull->center.z - owner->z;
    f32 inv = 1.0f / (sqrtf(to_x * to_x + to_y * to_y + to_z * to_z) + 0.0001f);
    fade = Max(fade, no_fade);
    to_x *= inv;
    to_y *= inv;
    to_z *= inv;

    f32 wind_x = pull->wind.x;
    f32 wind_y = pull->wind.y;
    f32 wind_z = pull->wind.z;
    f32 wind_inv = 1.0f / (sqrtf(wind_x * wind_x + wind_y * wind_y + wind_z * wind_z) + 0.0001f);
    wind_x *= wind_inv;
    wind_y *= wind_inv;
    wind_z *= wind_inv;
    f32 facing = -to_x * wind_x + -to_y * wind_y + -to_z * wind_z;
    if (facing < 0.996f) {
        to_x = -(to_x * -2.0f - wind_x * facing);
        to_y = -(to_y * -2.0f - wind_y * facing);
        to_z = -(to_z * -2.0f - wind_z * facing);
    }

    f32 damping = fade * fade;
    f32 strength = pull->strength + time * pull->strength_rate;
    f32 max_strength = pull->max_strength;
    self->field_0x1d8.x = damping * self->field_0x1d8.x;
    self->field_0x1d8.y = damping * self->field_0x1d8.y;
    self->field_0x1d8.z = damping * self->field_0x1d8.z;
    self->field_0x10c.x = damping * self->field_0x10c.x;
    self->field_0x10c.y = damping * self->field_0x10c.y;
    self->field_0x10c.z = damping * self->field_0x10c.z;
    self->field_0x1e4.x = damping * self->field_0x1e4.x;
    self->field_0x1e4.y = damping * self->field_0x1e4.y;
    self->field_0x1e4.z = damping * self->field_0x1e4.z;

    f32 push = (strength < max_strength ? strength : max_strength) * dt;
    f32 push_x = to_x * push;
    f32 push_y = to_y * push;
    f32 push_z = to_z * push;
    vel->field_0x6c.x = push_x + vel->field_0x6c.x;
    vel->field_0x6c.y = push_y + vel->field_0x6c.y;
    vel->field_0x6c.z = push_z + vel->field_0x6c.z;
    f32 vx = push_x + vel->velocity.x;
    f32 vy = push_y + vel->velocity.y;
    f32 vz = push_z + vel->velocity.z;
    vel->velocity.x = vx;
    vel->velocity.y = vy;
    vel->velocity.z = vz;

    f32 vel_inv = 1.0f / (sqrtf(vx * vx + vy * vy + vz * vz) + 0.0001f);
    owner = self->owner;
    f32 from_x = owner->x;
    f32 from_y = owner->y;
    f32 to_end_x = vx * vel_inv * 250.0f + from_x;
    f32 to_end_y = vy * vel_inv * 250.0f + from_y;
    UnkPullBox_l0db138 box = {from_x, from_y, to_end_x, to_end_y, to_end_x - from_x, to_end_y - from_y};
    UnkPullProbe_l0db138 probe(from_x, from_y, owner->z);
    UnkShapeTester_A5_b68* tester = Tester();
    UnkPullTransform_l0db138 xf = {};
    xf.m[15] = 1.0f;
    xf.m[10] = 1.0f;
    xf.m[5] = 1.0f;
    xf.m[0] = 1.0f;
    fn_7100d56604(reinterpret_cast<UnkWorld*>(tester), reinterpret_cast<const UnkQueryBox*>(&box),
                  pull->probe_shape, reinterpret_cast<const UnkMtx34*>(&xf), &probe, 2);

    vx = vel->velocity.x;
    vy = vel->velocity.y;
    vz = vel->velocity.z;
    if (time > duration && to_x * vx + to_y * vy + to_z * vz < 0.0f) {
        vel->velocity.x = -vx;
        vel->velocity.y = -vy;
        vel->velocity.z = -vz;
        vel->field_0x6c.x = -vel->field_0x6c.x;
        vel->field_0x6c.y = -vel->field_0x6c.y;
        vel->field_0x6c.z = -vel->field_0x6c.z;
        return;
    }
    if (!probe.found)
        return;
    owner = self->owner;
    f32 dx = probe.point.x - owner->x;
    f32 dy = probe.point.y - owner->y;
    f32 dz = probe.point.z - owner->z;
    f32 near = (dx * dx + dy * dy + dz * dz) / 62500.0f;
    f32 scale = 1.0f;
    if (!(near >= 1.0f))
        scale = Lerp(near, 1.0f, 0.0f);
    vel->velocity.x = vx * scale;
    vel->velocity.y = vy * scale;
    vel->velocity.z = vz * scale;
    vel->field_0x6c.x = scale * vel->field_0x6c.x;
    vel->field_0x6c.y = scale * vel->field_0x6c.y;
    vel->field_0x6c.z = scale * vel->field_0x6c.z;
}
