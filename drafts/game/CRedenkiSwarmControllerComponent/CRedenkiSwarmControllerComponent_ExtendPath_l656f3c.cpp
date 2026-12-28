// CRedenkiSwarmControllerComponent's unit (tools/tu_map.py unit 977): extends the swarm's path from its last
// point along `dir`, sweeping a sphere (fn_71006580e0) and sliding along what it hits, until the distance is
// used up, the path is full, the sweep is stuck or the hit faces back.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "base/math/Vector3.h"
#include "game/SLogicPathNode.h"
#include "game/logic/collision/UnkBvhTree.h"
#include "types.h"

#include <math.h>

using base::math::CVector3D;
using base::math::Vector3;


// As src/game/CRedenkiSwarmControllerComponent/CRedenkiSwarmControllerComponent_b38.cpp defines it.
struct UnkVec3Result {
    f32 x;
    f32 y;
    f32 z;
    UnkVec3Result(f32 x_, f32 y_, f32 z_) : x(x_), y(y_), z(z_) {}
    UnkVec3Result(const UnkVec3Result& o) : x(o.x), y(o.y), z(o.z) {}
};

// As src/game/CRedenkiSwarmControllerComponent/CRedenkiSwarmControllerComponent_Swarm_ovb0084.cpp defines them.
struct UnkRedenkiPathPoint_ovb0084 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual const Vector3* Position();  // 0x18
};

struct UnkRedenkiPath_ovb0084 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual u32 Count();  // 0x28
    virtual UnkRedenkiPathPoint_ovb0084* Point(u32 i);  // 0x30
};

// What a sweep hits: the point, the surface normal and the sweep's own normal there.
struct UnkSweepHit_l656f3c {
    Vector3 position;  // 0x0
    Vector3 normal;    // 0xc
    Vector3 facing;    // 0x18
    f32 field_0x24;
    f32 field_0x28;
    UnkSweepHit_l656f3c() : position(0.0f, 0.0f, 0.0f), normal(0.0f, 0.0f, 0.0f), facing(0.0f, 0.0f, 0.0f), field_0x24(0.0f), field_0x28(0.0f) {}
};

class UnkDaivoSwarm_b0012;
struct UnkSwarmPath_b0012;
struct UnkZeroVec_b0012;
struct UnkFlockingSwarm_fsc;
struct UnkSwarmList_fsc;

struct UnkRedenkiSwarm_l6580e0;
struct UnkProbeContact_l6580e0;
// Sweeps a sphere of radius `a` between the two points; false when nothing is hit.
bool fn_71006580e0(UnkRedenkiSwarm_l6580e0* self, const Vec2* from, const Vec2* to, f32 a, f32 b,
                   UnkProbeContact_l6580e0* out);
// As src/game/CFlockingSwarmControllerComponent/CFlockingSwarmControllerComponent_b39.cpp defines it.
void CFlockingSwarmControllerComponent_ComputePathPointValueIfUnset(UnkFlockingSwarm_fsc* self, u32 index, UnkSwarmList_fsc* list);

inline Vector3 operator+(const Vector3& a, const Vector3& b) {
    return Vector3(a.x + b.x, a.y + b.y, a.z + b.z);
}
inline Vector3 operator-(const Vector3& a, const Vector3& b) {
    return Vector3(a.x - b.x, a.y - b.y, a.z - b.z);
}
inline Vector3 operator*(const Vector3& a, f32 s) {
    return Vector3(a.x * s, a.y * s, a.z * s);
}
inline Vector3 operator-(const Vector3& a) {
    return Vector3(-a.x, -a.y, -a.z);
}
inline f32 Dot_l656f3c(const Vector3& a, const Vector3& b) {
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

inline bool IsNear_l656f3c(f32 a, f32 b) {
    return a - 0.001f <= b && a + 0.001f >= b;
}

inline bool Sweep_l656f3c(UnkDaivoSwarm_b0012* self, const Vector3& from, const Vector3& to, f32 radius, f32 limit,
                                 UnkSweepHit_l656f3c* hit) {
    return fn_71006580e0(reinterpret_cast<UnkRedenkiSwarm_l6580e0*>(self), reinterpret_cast<const Vec2*>(&from),
                         reinterpret_cast<const Vec2*>(&to), radius, limit, reinterpret_cast<UnkProbeContact_l6580e0*>(hit));
}

inline void AddPoint_l656f3c(UnkDaivoSwarm_b0012* self, UnkRedenkiPath_ovb0084* path, const Vector3& point) {
    fn_71010592b0(reinterpret_cast<UnkMinimapPath_CMinimapData*>(path), reinterpret_cast<const CVector3D*>(&point));
    CFlockingSwarmControllerComponent_ComputePathPointValueIfUnset(reinterpret_cast<UnkFlockingSwarm_fsc*>(self), path->Count() - 1,
                                                                   reinterpret_cast<UnkSwarmList_fsc*>(path));
}

// `speed` is the distance left (consumed) and `offset` receives the sweep's offset; the declaration
// in CDaivoSwarmControllerComponent_Swarm_ovb0012.cpp marks both const.
void fn_7100656f3c(UnkDaivoSwarm_b0012* self, UnkSwarmPath_b0012* swarm_path, const UnkVec3Result* dir_in,
                   const f32* speed, bool* out, const UnkZeroVec_b0012* offset, f32 radius, f32 limit) {
    auto* path = reinterpret_cast<UnkRedenkiPath_ovb0084*>(swarm_path);
    f32* remaining = const_cast<f32*>(speed);
    Vector3* sweep_offset = reinterpret_cast<Vector3*>(const_cast<UnkZeroVec_b0012*>(offset));
    const Vector3& along = *reinterpret_cast<const Vector3*>(dir_in);

    Vector3 from = *path->Point(path->Count() - 1)->Position();
    f32 length = sqrtf(dir_in->x * dir_in->x + dir_in->y * dir_in->y + dir_in->z * dir_in->z);
    Vector3 dir = along * (1.0f / (length + 0.0001f));
    Vector3 current(from.x, from.y, from.z);
    if (!(*remaining > 0.0f))
        return;

    s32 stuck = 0;
    bool can_retry = true;
    while (*remaining > 0.0f) {
        Vector3 target = dir * *remaining + current;
        UnkSweepHit_l656f3c hit;
        if (!Sweep_l656f3c(self, from, target, radius, limit, &hit)) {
            AddPoint_l656f3c(self, path, target);
            *remaining = 0.0f;
            *out = false;
            return;
        }
        *sweep_offset = dir * radius;
        target = hit.position - *sweep_offset;
        Vector3 step = target - current;
        f32 distance = sqrtf(Dot_l656f3c(step, step));
        if (IsNear_l656f3c(distance, 0.0f))
            ++stuck;
        else
            stuck = 0;
        bool retry = false;
        if (Dot_l656f3c(dir, step) >= 0.0f) {
            AddPoint_l656f3c(self, path, target);
            *remaining -= distance;
            from = target;
            current = Vector3(from.x, from.y, from.z);
            retry = true;
        } else if (!can_retry) {
            *out = true;
            return;
        }
        can_retry = retry;
        // Facing almost straight back into the surface: give up.
        if (Dot_l656f3c(hit.facing, hit.normal) < -0.966f) {
            *out = true;
            return;
        }
        // Slide along the surface, sideways to the facing in the horizontal plane.
        Vector3 side(hit.facing.y, -hit.facing.x, 0.0f);
        if (hit.normal.x * side.x + hit.normal.y * side.y + hit.normal.z * side.z < 0.0f)
            dir = -side;
        else
            dir = side;
        if (stuck > 10)
            return;
        if (path->Count() >= 51)
            return;
    }
}
