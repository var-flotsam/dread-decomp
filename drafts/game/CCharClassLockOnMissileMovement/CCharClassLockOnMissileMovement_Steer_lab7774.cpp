// CCharClassLockOnMissileMovement unit: one step of a missile along its path of points: pulls the position back to
// the current segment and turns the velocity towards the next point, with a sideways swing.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/global/CFilePathStrId.h"
#include "base/math/UnkZeroVector3.h"
#include "base/math/Vector3.h"
#include "game/CCharClassLockOnMissileMovement.h"
#include "game/UnkTU83.h"
#include "game/UnkTUProperty.h"
#include "game/UnkVec3fOps.h"
#include "reflected/CLockOnMissileMovement/CTunableLockOnMissileMovement.h"
#include "types.h"

using base::math::Vector3;

__attribute__((visibility("hidden"))) extern const u8 g_unk_710164b870[];

struct UnkLockOnMissileMover;

struct UnkLockOnMissileMoverVtable {
    void* pad_0x0[0x338 / 8];
    void (*vf_0x338)(UnkLockOnMissileMover* self, const Vector3* pos, const base::math::CVector3D& velocity,
                     const u8* name, const base::global::CFilePathStrId& path);
};

struct UnkLockOnMissilePoints {
    u8 pad_0x0[0x8];
    u32 count;
    u8 pad_0xc[0x4];
};

struct UnkLockOnMissileMover {
    UnkLockOnMissileMoverVtable* vtable;
    u8 pad_0x8[0x600];
    bool field_0x608;
    u8 pad_0x609[0x3b];
    Vector3 field_0x644;
    u8 pad_0x650[0x1e0];
    UnkLockOnMissilePoints points;  // 0x830
    u8 pad_0x840[0x28];
    bool field_0x868;
};
static_assert(__builtin_offsetof(UnkLockOnMissileMover, field_0x868) == 0x868, "layout");

inline const Vector3& PathPoint_lab7774(UnkLockOnMissileMover* self, u32 index) {
    return *reinterpret_cast<const Vector3*>(fn_71000cc374(&self->points, index));
}

inline bool IsNear_lab7774(f32 a, f32 b) {
    return a - 0.001f <= b && a + 0.001f >= b;
}

inline f32 AtLeast_lab7774(f32 value, f32 low) {
    return !(value < low) ? value : low;
}

inline void Add_lab7774(Vector3& v, const Vector3& by) {
    v.x += by.x;
    v.y += by.y;
    v.z += by.z;
}

// Turns from one direction towards another by a fraction, reaching it at 1.
inline Vector3 Blend_lab7774(const Vector3& from, const Vector3& to, f32 fraction) {
    if (fraction >= 1.0f)
        return to;
    return from * (1.0f - fraction) + to * fraction;
}

// NON_MATCHING(minor): order of the first loads, two spill slots exchanged, a few registers
void fn_7100ab7774(UnkLockOnMissileMover* self, Vector3* pos, Vector3* vel, u32* index, f32* phase,
                   f32 dt) {
    if (*index >= self->points.count) {
        *pos = *vel * dt + *pos;
        self->field_0x868 = true;
        return;
    }

    const auto& tunable = reinterpret_cast<const CLockOnMissileMovement::CTunableLockOnMissileMovement&>(
        g_tunable_lock_on_missile_movement);
    f32 steeringSpeed = tunable.fSteeringSpeed;
    f32 stabalizingSpeed = tunable.fStabalizingSpeed;
    f32 maxDistance = tunable.fFromEdgeMaxDistance;
    f32 noiseFrequency = tunable.fNoiseFrequency;
    f32 noiseAmplitude = tunable.fNoiseAmplitude;
    const f32 moveZ = vel->z * dt;
    Vector3 move(vel->x * dt, vel->y * dt, moveZ);
    Vector3 next = move + *pos;
    const Vector3& end_point = PathPoint_lab7774(self, self->points.count - 1);
    const Vector3 toTarget = end_point - self->field_0x644;
    Vector3 last = end_point;
    Vector3 velDir = Normalized(*vel);
    f32 speed = Length(*vel);

    Vector3 from = PathPoint_lab7774(self, *index - 1);
    Vector3 to = PathPoint_lab7774(self, *index);
    if (IsNear_lab7774(from.x, to.x) && IsNear_lab7774(from.y, to.y) && IsNear_lab7774(from.z, to.z)) {
        ++*index;
        return;
    }

    f32 frequency = AtLeast_lab7774(noiseFrequency, 0.0f) * 0.01f;
    f32 gain = AtLeast_lab7774(steeringSpeed, 1.0f) * 0.01f;
    f32 turn = AtLeast_lab7774(stabalizingSpeed, 1.0f) * 0.01f;
    f32 amplitude = AtLeast_lab7774(noiseAmplitude, 1.0f) * 0.01f;
    const Vector3 seg = to - from;
    Vector3 flat(next.x, next.y, 0.0f);
    f32 ratio = DistanceSq(last, flat) / LengthSq(toTarget);
    Vector3 segDir = Normalized(seg);
    f32 t = Dot(seg, flat - from) / LengthSq(seg);
    if (t >= 1.0f)
        ++*index;

    Vector3 dir;
    Vector3 end;
    if (!(t >= 0.0f) || *index >= self->points.count) {
        end = next;
        dir = Blend_lab7774(velDir, segDir, gain * dt);
    } else {
        Vector3 off = (from + seg * t) - flat;
        Vector3 offDir = Normalized(off);
        f32 edge = AtLeast_lab7774(maxDistance, 1.0f);
        f32 dist = Length(off);
        f32 reach = dist / edge;
        const bool field_0x608 = self->field_0x608;
        if (field_0x608)
            speed *= 0.5f;
        Vector3 step;
        if (field_0x608)
            step = off * gain * dt;
        else
            step = offDir * dt * reach * gain;
        const f32 z = step.z + next.z;
        const f32 y = step.y + next.y;
        const f32 x = step.x + next.x;
        next = Vector3(x, y, z);

        Vector3 delta = next - *pos;
        if (!field_0x608 && IsNear_lab7774(LengthSq(delta), 0.0f)) {
            self->vtable->vf_0x338(self, &next, g_unk_7101647790, g_unk_710164b870, g_empty_file_path_id);
            return;
        }

        Vector3 deltaDir = Normalized(delta);
        Vector3 side = Cross(Vector3(0.0f, 0.0f, 1.0f), deltaDir);
        Vector3 weave = segDir + side * sinf(*phase) * amplitude * ratio;
        Vector3 turned = Blend_lab7774(deltaDir, weave, turn * dt);
        end = next;

        Vector3 point = PathPoint_lab7774(self, *index);
        Vector3 toPoint(point.x - next.x, point.y - next.y, 0.0f);
        dir = Blend_lab7774(turned, Normalized(toPoint), gain * dt);
    }

    *phase = frequency * dt + *phase;
    *vel = dir * speed;
    if (self->field_0x608)
        *pos = end;
    else
        Add_lab7774(*pos, *vel * dt);
}
