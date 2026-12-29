// CRedenkiSwarmControllerComponent's unit (977): leads a path on to a target without a sharp turn: takes the
// route's points while each turns less than the tuned angle, else adds a point turned by that angle and looks
// for a route from there, until the distance is used up.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/math/CVector.h"
#include "game/CFlockingSwarmControllerComponent.h"
#include "game/SLogicPathNode.h"
#include "game/UnkVec3fOps.h"
#include "game/navmesh/SNavMeshPath.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;
using base::math::Vector3;

struct UnkSmoothPathPoint_l657a04 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual const Vector3* Position();  // 0x18
};

// A path as the queries see it.
struct UnkSmoothPath_l657a04 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual u32 Count();                               // 0x28
    virtual UnkSmoothPathPoint_l657a04* Point(u32 i);  // 0x30
};

// The route search's scratch space, with the route it found.
struct UnkRouteScratch_l657a04 {
    u8 pad_0x0[0x10];
    u8 route[0x12a88 - 0x10];  // 0x10

    UnkRouteScratch_l657a04() { fn_71002acfe4(this); }
    ~UnkRouteScratch_l657a04() { fn_71002ad0dc(reinterpret_cast<UnkObject_71002ad0dc*>(this)); }
    UnkSmoothPath_l657a04* Route() { return reinterpret_cast<UnkSmoothPath_l657a04*>(route); }
};
static_assert(sizeof(UnkRouteScratch_l657a04) == 0x12a88, "scratch size");

struct UnkSmoothTuning_l657a04 {
    u8 pad_0x0[0x478];
    f32 extraDistance;  // 0x478
    u8 pad_0x47c[0x4bc - 0x47c];
    f32 maxTurn;     // 0x4bc
    f32 turnLength;  // 0x4c0
};

struct UnkSmoothSwarm_l657a04 {
    u8 pad_0x0[0x560];
    UnkSmoothTuning_l657a04* tuning;  // 0x560
};

// What a sweep hits.
struct UnkSweepHit_l657a04 {
    CVector3D position;
    CVector3D normal;    // 0xc
    CVector3D facing;    // 0x18
    f32 fraction;        // 0x24
    f32 field_0x28;
};

// Sweeps a sphere of `radius`; false when nothing is hit.
struct UnkRedenkiSwarm_l6580e0;
struct UnkProbeContact_l6580e0;
struct Vec2;
bool fn_71006580e0(UnkRedenkiSwarm_l6580e0* self, const Vec2* from, const Vec2* to, f32 a, f32 b,
                   UnkProbeContact_l6580e0* out);

static inline void AddPoint_l657a04(UnkSmoothPath_l657a04* path, const Vector3* point) {
    fn_71010592b0(reinterpret_cast<UnkMinimapPath_CMinimapData*>(path), reinterpret_cast<const CVector3D*>(point));
}

static inline bool Sweep_l657a04(UnkSmoothSwarm_l657a04* self, const Vector3& from, const Vector3& to,
                                 UnkSweepHit_l657a04* hit, f32 radius, f32 limit) {
    return fn_71006580e0(reinterpret_cast<UnkRedenkiSwarm_l6580e0*>(self), reinterpret_cast<const Vec2*>(&from),
                         reinterpret_cast<const Vec2*>(&to), radius, limit, reinterpret_cast<UnkProbeContact_l6580e0*>(hit));
}

static inline void To2D_l657a04(CVector2D* out, const Vector3* v) {
    fn_710007b430(out, reinterpret_cast<const CVector3D*>(v));
}

static inline bool FindRoute_l657a04(UnkSmoothSwarm_l657a04* self, CVector2D* from, CVector2D* to,
                                     UnkRouteScratch_l657a04* scratch, bool flag) {
    return fn_710073cbe4(reinterpret_cast<UnkRedenkiSwarm_ovb0084*>(self), from, to,
                         reinterpret_cast<UnkRedenkiScratch_ovb0084*>(scratch), flag);
}

// The angle between two directions.
inline f32 Angle_l657a04(const Vector3& a, const Vector3& b) {
    f32 cosine = Dot(a, b) / (Length(a) * Length(b));
    if (cosine >= 1.0f)
        return 0.0f;
    if (cosine <= -1.0f)
        return 3.1415927f;
    return acosf(cosine);
}

static inline f32 Sign_l657a04(f32 v) { return (v > 0.0f) - (v < 0.0f); }

bool fn_7100657a04(UnkSmoothSwarm_l657a04* self, UnkSmoothPath_l657a04* path, const Vector3* target, f32 radius,
                   f32 limit, bool* blocked, bool flag) {
    const u32 count = path->Count();
    if (count < 2)
        return false;
    Vector3 last = *path->Point(count - 1)->Position();
    Vector3 way = last - *path->Point(count - 2)->Position();

    bool again = true;
    UnkRouteScratch_l657a04 scratch;
    bool found;
    {
        CVector2D from;
        To2D_l657a04(&from, &last);
        CVector2D to;
        To2D_l657a04(&to, target);
        found = FindRoute_l657a04(self, &from, &to, &scratch, flag);
    }
    if (found) {
        UnkSmoothPath_l657a04* route = scratch.Route();
        f32 distance = self->tuning->extraDistance;
        for (u32 i = 1; i < route->Count(); ++i) {
            const Vector3 to = *route->Point(i)->Position();
            const Vector3 from = *route->Point(i - 1)->Position();
            distance += Distance(to, from);
        }

        while (again) {
            again = false;
            for (u32 i = 1; i < route->Count(); ++i) {
                Vector3 point = *route->Point(i)->Position();
                const Vector3 start = *route->Point(i - 1)->Position();
                const Vector3 previous(start.x, start.y, start.z);
                const Vector3 step = point - previous;
                if (Angle_l657a04(way, step) > self->tuning->maxTurn) {
                    // Too sharp: turn only as far as allowed, and go on from there.
                    Vector3 turned;
                    turned = RotateVec3AboutZ(way, self->tuning->maxTurn * Sign_l657a04(step.y * way.x - step.x * way.y));
                    turned = Normalized(turned);
                    f32 length = self->tuning->turnLength;
                    UnkSweepHit_l657a04 hit = {};
                    point = previous + turned * length;
                    const Vector3 reach = turned * radius;
                    if (Sweep_l657a04(self, start, point + reach, &hit, radius, limit)) {
                        if (length * hit.fraction < radius) {
                            *blocked = true;
                            return true;
                        }
                        point = Vector3(hit.position.x - reach.x, hit.position.y - reach.y, hit.position.z - reach.z);
                        length = Distance(point, previous);
                    }
                    AddPoint_l657a04(path, &point);
                    last = point;
                    distance -= length;
                    way = turned;
                    CVector2D from;
                    To2D_l657a04(&from, &last);
                    CVector2D to;
                    To2D_l657a04(&to, target);
                    if (!FindRoute_l657a04(self, &from, &to, &scratch, false))
                        return false;
                    again = distance > 0.0f;
                    break;
                }
                AddPoint_l657a04(path, &point);
                distance -= Length(step);
                way = step;
            }
        }
        return true;
    }
    return false;
}
