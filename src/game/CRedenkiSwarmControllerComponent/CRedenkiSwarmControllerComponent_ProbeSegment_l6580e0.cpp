// CRedenkiSwarmControllerComponent's unit (977): probes the segment between two points against the swarm's
// collision shape (vf_0x1b8) and against the navigation mesh, and gives the nearer of the two contacts.
// Returns whether either was hit.
// fn_7100656f3c, here because the compiler needs fn_71006580e0's body to see that it only reads the two points,
// extends the swarm's path from its last point along a direction: it sweeps a sphere (fn_71006580e0) and slides along
// what it hits, until the distance is used up, the path is full, the sweep is stuck or the hit faces back.
// fn_7100657a04, here for the same reason, leads a path on to a target without a sharp turn: it takes the route's
// points while each turns no more than the tuned angle, else adds a point turned by that angle and looks for a
// route from there, until the distance is used up.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/global/CRntVector.h"
#include "base/math/CVector.h"
#include "base/math/Vector3.h"
#include "game/CAbilityMultiLockon.h"
#include "game/CFlockingSwarmControllerComponent.h"
#include "game/SLogicPathNode.h"
#include "game/UnkNavMeshManager.h"
#include "game/UnkOffsetScratch_b65a4.h"
#include "game/UnkRedenkiPath_ovb0084.h"
#include "game/UnkTU2509.h"
#include "game/UnkTU365.h"
#include "game/UnkVec3Result.h"
#include "game/logic/collision/UnkBvhTree.h"
#include "game/logic/collision/UnkShapeQuery_d56604.h"
#include "reflected/CCharClassRedenkiSwarmControllerComponent.h"
#include "types.h"

static inline UnkShapeTester_A5_b68* Tester_l6580e0() {
    UnkShapeTester_A5_b68* t = g_unk_71726a47a0;
    if (!t) {
        t = static_cast<UnkShapeTester_A5_b68*>(AllocateObject(8, 0x3f));
        fn_7100d5134c(t);
        g_unk_71726a47a0 = t;
    }
    return t;
}

static inline UnkNavMeshManager* NavMeshManager_l6580e0() {
    UnkNavMeshManager* manager = g_unk_71726a4510;
    if (!manager) {
        manager = static_cast<UnkNavMeshManager*>(AllocateObject(0x62ec8, 0x3f));
        fn_7100ebf278(manager);
        g_unk_71726a4510 = manager;
    }
    return manager;
}

// A segment: its ends and the offset between them.
struct UnkProbeSegment_l6580e0 {
    Vec2 start;
    Vec2 end;
    Vec2 delta;
    UnkProbeSegment_l6580e0(const Vec2& s, const Vec2& e) : start(s), end(e), delta(e.x - s.x, e.y - s.y) {}
};

// Where a probe touched: the point, the normal, and the distance along the probe (+0x24).
struct UnkProbeContact_l6580e0 {
    f32 x, y, z;
    f32 nx, ny, nz;
    f32 field_0x18;
    f32 field_0x1c;
    f32 field_0x20;
    f32 distance;  // 0x24
    f32 field_0x28;
    UnkProbeContact_l6580e0()
        : x(0.0f), y(0.0f), z(0.0f), nx(0.0f), ny(0.0f), nz(0.0f), field_0x18(0.0f), field_0x1c(0.0f),
          field_0x20(0.0f), distance(0.0f), field_0x28(0.0f) {}
    UnkProbeContact_l6580e0& operator=(const UnkProbeContact_l6580e0& o) {
        x = o.x;
        y = o.y;
        z = o.z;
        nx = o.nx;
        ny = o.ny;
        nz = o.nz;
        field_0x18 = o.field_0x18;
        field_0x1c = o.field_0x1c;
        field_0x20 = o.field_0x20;
        distance = o.distance;
        field_0x28 = o.field_0x28;
        return *this;
    }
};

// The collision probe's result (vtable g_unk_7101a23080).
struct UnkProbeHit_l6580e0 {
    void** vtable;
    s32 field_0x8;
    UnkProbeContact_l6580e0 contact;  // 0xc
    bool hit;                         // 0x38
    u8 pad_0x39[0x7];
    f32 origin_x;                     // 0x40
    f32 origin_y;                     // 0x44
    f32 origin_z;                     // 0x48
    void* field_0x50;
    explicit UnkProbeHit_l6580e0(const Vec2& o)
        : field_0x8(-1) {
        vtable = g_unk_7101a23080 + 2;
        hit = false;
        origin_x = o.x;
        origin_y = o.y;
        origin_z = 0.0f;
        field_0x50 = nullptr;
    }
};
static_assert(__builtin_offsetof(UnkProbeHit_l6580e0, origin_x) == 0x40, "layout");

// The navigation mesh probe's result: the cell and side, then the contact.
struct UnkProbeNavHit_l6580e0 {
    u16 cell;
    u8 side;
    UnkProbeContact_l6580e0 contact;  // 0x4
    UnkProbeNavHit_l6580e0() : cell(0xffff), side(0xff) {}
};

// The swarm's collision shape, with its transform at +0x8.
struct UnkProbeShape_l6580e0 {
    void* field_0x0;
    f32 transform[12];  // 0x8
};

struct UnkRedenkiSwarm_l6580e0;
struct UnkRedenkiSwarmVtable_l6580e0 {
    void* pad_0x0[0x1b8 / 8];
    UnkProbeShape_l6580e0* (*GetShape)(UnkRedenkiSwarm_l6580e0* self);  // 0x1b8
};
struct UnkRedenkiSwarm_l6580e0 {
    UnkRedenkiSwarmVtable_l6580e0* vtable;
};

bool fn_71006580e0(UnkRedenkiSwarm_l6580e0* self, const Vec2* from, const Vec2* to, f32 a, f32 b,
                   UnkProbeContact_l6580e0* out) {
    UnkProbeSegment_l6580e0 segment(*from, *to);
    UnkProbeShape_l6580e0* shape = self->vtable->GetShape(self);
    UnkProbeHit_l6580e0 hit(segment.start);
    fn_7100d56604(reinterpret_cast<UnkWorld*>(Tester_l6580e0()), reinterpret_cast<const UnkQueryBox*>(&segment),
                  reinterpret_cast<UnkShape_7100d56604*>(shape), reinterpret_cast<const UnkMtx34*>(shape->transform), &hit, 0);

    const UnkProbeContact_l6580e0* best = nullptr;
    f32 best_distance = 3.4028235e38f;
    if (hit.hit) {
        best = &hit.contact;
        best_distance = hit.contact.distance;
    }
    UnkProbeNavHit_l6580e0 nav;
    if (fn_7100ebfa7c(NavMeshManager_l6580e0(), reinterpret_cast<const UnkSweep2D*>(&segment), reinterpret_cast<Result*>(&nav), a, 0, b) &&
        nav.contact.distance < best_distance)
        best = &nav.contact;
    if (!best)
        return false;
    *out = *best;
    return true;
}

using base::math::CVector2D;
using base::math::CVector3D;
using base::math::Vector3;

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
struct UnkRedenkiSwarm_ovb0084;

// As src/game/CFlockingSwarmControllerComponent/CFlockingSwarmControllerComponent_b39.cpp defines it.
void CFlockingSwarmControllerComponent_ComputePathPointValueIfUnset(UnkRedenkiSwarm_ovb0084* self, u32 index,
                                                                    UnkRedenkiPath_ovb0084* path);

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
    CFlockingSwarmControllerComponent_ComputePathPointValueIfUnset(reinterpret_cast<UnkRedenkiSwarm_ovb0084*>(self),
                                                                   path->Count() - 1, path);
}

// `speed` is the distance left (consumed) and `offset` receives the sweep's offset; the declaration
// in CDaivoSwarmControllerComponent_Swarm_ovb0012.cpp marks both const.
void fn_7100656f3c(UnkDaivoSwarm_b0012* self, UnkSwarmPath_b0012* swarm_path, const UnkVec3Result* dir_in, f32 radius, f32 limit, const f32* speed, bool* out, const UnkZeroVec_b0012* offset) {
    auto* path = reinterpret_cast<UnkRedenkiPath_ovb0084*>(swarm_path);
    f32* remaining = const_cast<f32*>(speed);
    Vector3* sweep_offset = reinterpret_cast<Vector3*>(const_cast<UnkZeroVec_b0012*>(offset));
    const Vector3& along = *reinterpret_cast<const Vector3*>(dir_in);

    Vector3 from = *path->Point(path->Count() - 1)->Position();
    f32 length = sqrtf(dir_in->x * dir_in->x + dir_in->y * dir_in->y + dir_in->z * dir_in->z);
    Vector3 dir = along * (1.0f / (length + 0.0001f));

    s32 stuck = 0;
    bool can_retry = true;
    while (*remaining > 0.0f) {
        Vector3 target = dir * *remaining + from;
        UnkSweepHit_l656f3c hit;
        if (!Sweep_l656f3c(self, from, target, radius, limit, &hit)) {
            AddPoint_l656f3c(self, path, target);
            *remaining = 0.0f;
            *out = false;
            return;
        }
        *sweep_offset = dir * radius;
        target = hit.position - *sweep_offset;
        Vector3 step = target - from;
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

// The swarm's tuning, as fn_7100657a04 reads it.
struct UnkTunedSwarm_l657a04 {
    u8 pad_0x0[0x560];
    const CCharClassRedenkiSwarmControllerComponent* tuning;  // 0x560
};

base::math::Vector3 RotateVec3AboutZ(const base::math::Vector3& v, f32 angle);

inline f32 Length_l657a04(const Vector3& v) {
    return sqrtf(v.x * v.x + v.y * v.y + v.z * v.z);
}
inline f32 Distance_l657a04(const Vector3& a, const Vector3& b) {
    return Length_l657a04(a - b);
}
inline Vector3 Normalized_l657a04(const Vector3& v) {
    return v * (1.0f / (Length_l657a04(v) + 0.0001f));
}

// The angle between two directions.
inline f32 Angle_l657a04(const Vector3& a, const Vector3& b) {
    f32 cosine = Dot_l656f3c(a, b) / (Length_l657a04(a) * Length_l657a04(b));
    if (cosine >= 1.0f)
        return 0.0f;
    if (cosine <= -1.0f)
        return 3.1415927f;
    return acosf(cosine);
}

static inline f32 Sign_l657a04(f32 v) { return (v > 0.0f) - (v < 0.0f); }

static inline const CVector3D* AsVector_l657a04(const Vector3& v) { return reinterpret_cast<const CVector3D*>(&v); }

static inline void AddPoint_l657a04(UnkRedenkiPath_ovb0084* path, const Vector3& point) {
    fn_71010592b0(reinterpret_cast<UnkMinimapPath_CMinimapData*>(path), AsVector_l657a04(point));
}

static inline bool FindRoute_l657a04(UnkTunedSwarm_l657a04* self, CVector2D* from, CVector2D* to,
                                     UnkOffsetScratch_b65a4* scratch, bool flag) {
    return fn_710073cbe4(reinterpret_cast<UnkRedenkiSwarm_ovb0084*>(self), from, to,
                         reinterpret_cast<UnkRedenkiScratch_ovb0084*>(scratch), flag);
}

bool fn_7100657a04(UnkTunedSwarm_l657a04* self, UnkRedenkiPath_ovb0084* path, const CVector3D* target, f32 radius,
                   f32 limit, bool* blocked, bool flag) {
    const u32 count = path->Count();
    if (count < 2)
        return false;
    Vector3 last = *path->Point(count - 1)->Position();
    Vector3 way = last - *path->Point(count - 2)->Position();

    bool again = true;
    UnkOffsetScratch_b65a4 scratch;
    bool found;
    {
        CVector2D from;
        fn_710007b430(&from, AsVector_l657a04(last));
        CVector2D to;
        fn_710007b430(&to, target);
        found = FindRoute_l657a04(self, &from, &to, &scratch, flag);
    }
    if (!found)
        return false;

    // The route as the search fills it.
    UnkRedenkiPath_ovb0084* route = reinterpret_cast<UnkRedenkiPath_ovb0084*>(scratch.data + 0x10);
    f32 distance = self->tuning->fDistToEndRecovery;
    for (u32 i = 1; i < route->Count(); ++i) {
        const Vector3 to = *route->Point(i)->Position();
        const Vector3 from = *route->Point(i - 1)->Position();
        distance += Distance_l657a04(to, from);
    }

    while (again) {
        again = false;
        for (u32 i = 1; i < route->Count(); ++i) {
            Vector3 point = *route->Point(i)->Position();
            const Vector3 start = *route->Point(i - 1)->Position();
            const Vector3 step = point - start;
            if (Angle_l657a04(step, way) > self->tuning->field_0x4bc) {
                // Too sharp: turn only as far as allowed, and go on from there.
                Vector3 turned;
                turned = RotateVec3AboutZ(way, self->tuning->field_0x4bc * Sign_l657a04(step.y * way.x - step.x * way.y));
                turned = Normalized_l657a04(turned);
                f32 length = self->tuning->fMinDistForAngleLimit;
                point = start + turned * length;
                const Vector3 reach = turned * radius;
                UnkSweepHit_l656f3c hit;
                if (Sweep_l656f3c(reinterpret_cast<UnkDaivoSwarm_b0012*>(self), start, point + reach, radius, limit,
                                  &hit)) {
                    if (length * hit.field_0x24 < radius) {
                        *blocked = true;
                        return true;
                    }
                    point = hit.position - reach;
                    length = Distance_l657a04(point, start);
                }
                AddPoint_l657a04(path, point);
                last = point;
                distance -= length;
                way = turned;
                CVector2D from;
                fn_710007b430(&from, AsVector_l657a04(last));
                CVector2D to;
                fn_710007b430(&to, target);
                again = FindRoute_l657a04(self, &from, &to, &scratch, false);
                if (!again)
                    return false;
                again &= distance > 0.0f;
                break;
            }
            AddPoint_l657a04(path, point);
            distance -= Length_l657a04(step);
            way = step;
        }
    }
    return true;
}
