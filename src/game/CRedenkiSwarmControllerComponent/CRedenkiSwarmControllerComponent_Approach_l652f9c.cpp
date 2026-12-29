// CRedenkiSwarmControllerComponent's unit: finds a route from the target to the swarm's goal and places the
// swarm on it: a point `reach` (+100) along the route's first leg, else the target's own position; the
// navigation probe (fn_7100652df0) decides.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>
#include "base/math/CVector.h"
#include "base/math/Vector3.h"
#include "game/CFlockingSwarmControllerComponent.h"
#include "game/CRedenkiSwarmControllerComponent.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU1161.h"
#include "game/UnkTU2553.h"
#include "game/UnkVec3Result.h"
#include "game/logic/collision/UnkBvhTree.h"
#include "game/navmesh/SNavMeshPath.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;
using base::math::Vector3;

struct UnkObject_71002ad0dc;
struct UnkParent_71007455dc;
struct UnkNavPoint_l652df0;

bool fn_7100652df0(const UnkNavPoint_l652df0* pos, const UnkNavPoint_l652df0* target, f32 scale, u32 count,
                   const UnkNavPoint_l652df0* dir, u32* steps);

struct UnkRedenkiScratch_ovb0084 {
    u8 pad_0x0[0x10];
    u8 path[0x8];  // 0x10, the route found (an UnkRedenkiPath_ovb0084)
    u8 pad_0x18[0x12a88 - 0x18];
    UnkRedenkiScratch_ovb0084() { fn_71002acfe4(this); }
    ~UnkRedenkiScratch_ovb0084() { fn_71002ad0dc(reinterpret_cast<UnkObject_71002ad0dc*>(this)); }
};

struct UnkRedenkiPathPoint_l652f9c {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual const Vector3* Position();  // 0x18
};

// The route as the query fills it: its point count (vf_0x28) and points (vf_0x30).
struct UnkRedenkiPath_l652f9c {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual u32 Count();                                 // 0x28
    virtual UnkRedenkiPathPoint_l652f9c* Point(u32 i);  // 0x30
};

struct UnkRedenkiTuning_l652f9c {
    u8 pad_0x0[0x58];
    bool field_0x58;
};

struct UnkRedenkiSwarm_l652f9c {
    u8 pad_0x0[0x560];
    UnkRedenkiTuning_l652f9c* tuning;  // 0x560
};

struct UnkPlayerStateSub_l652f9c {
    u8 pad_0x0[0x10];
    s32 state;  // 0x10
};

struct UnkPlayerState_l652f9c {
    u8 pad_0x0[0x2d08];
    UnkPlayerStateSub_l652f9c* sub;  // 0x2d08
};

struct UnkPlayer_l652f9c {
    u8 pad_0x0[0x208];
    UnkPlayerState_l652f9c* state;  // 0x208
};

struct UnkGameManagerFlags_l652f9c {
    u8 pad_0x0[0xc4];
    bool field_0xc4;
    bool field_0xc5;
};

inline Vector3 operator+(const Vector3& a, const Vector3& b) {
    return Vector3(a.x + b.x, a.y + b.y, a.z + b.z);
}
static inline Vector3 operator-(const Vector3& a, const Vector3& b) {
    return Vector3(a.x - b.x, a.y - b.y, a.z - b.z);
}
static inline Vector3 operator*(const Vector3& a, f32 s) {
    return Vector3(a.x * s, a.y * s, a.z * s);
}
static inline Vector3 operator-(const Vector3& a) {
    return Vector3(-a.x, -a.y, -a.z);
}
static inline f32 Length_l652f9c(const Vector3& a) {
    return sqrtf(a.x * a.x + a.y * a.y + a.z * a.z);
}

// Whether the swarm's rings, `rings` of them from `pos` along `dir` to `end`, stand on the navigation mesh.
static inline bool Fits_l652f9c(const Vector3* pos, const Vector3& end, f32 scale, u32 rings, const Vector3* dir, u32* steps) {
    return fn_7100652df0(reinterpret_cast<const UnkNavPoint_l652df0*>(pos), reinterpret_cast<const UnkNavPoint_l652df0*>(&end),
                         scale, rings, reinterpret_cast<const UnkNavPoint_l652df0*>(dir), steps);
}

// The swarm's place when it is not on the first leg: at `start`, facing back along that leg.
inline bool FromStart_l652f9c(UnkRedenkiPath_l652f9c* route, const Vector3& start, f32 reach, const f32& scale, u32 rings,
                              Vector3* pos, Vector3* dir, u32* steps, Vector3& end) {
    *pos = start;
    const Vector3* first = route->Point(0)->Position();
    const Vector3* second = route->Point(1)->Position();
    *dir = Vector3(first->x - second->x, first->y - second->y, first->z - second->z);
    f32 back = Length_l652f9c(*dir);
    dir->x /= back;
    dir->y /= back;
    dir->z /= back;
    end = *dir * reach + *pos;
    return Fits_l652f9c(pos, end, scale, rings, dir, steps);
}

bool fn_7100652f9c(UnkRedenkiSwarm_l652f9c* self, UnkParent_71007455dc* target, u32 count, Vector3* pos,
                   Vector3* dir, f32* scale, u32* steps) {
    UnkRedenkiScratch_ovb0084 scratch;
    UnkVec3Result start = fn_7100745e24(target);
    CVector2D goal;
    {
        UnkVec3Result goal3 = fn_710064fef8(reinterpret_cast<UnkSwarmHold_b66a4*>(self));
        fn_710007b430(&goal, reinterpret_cast<const CVector3D*>(&goal3));
    }

    bool flag = false;
    if (!self->tuning->field_0x58) {
        UnkPlayer_l652f9c* player = reinterpret_cast<UnkPlayer_l652f9c*>(fn_7100dec788(g_unk_7101d47310));
        if (player && player->state && player->state->sub && player->state->sub->state == 6) {
            UnkGameManagerFlags_l652f9c* flags = reinterpret_cast<UnkGameManagerFlags_l652f9c*>(g_unk_7101d47310);
            if (!flags->field_0xc5)
                flag = flags->field_0xc4;
        }
    }

    {
        CVector2D from;
        fn_710007b430(&from, reinterpret_cast<const CVector3D*>(&start));
        Vec2 to = reinterpret_cast<const Vec2&>(goal);
        if (!fn_710073cbe4(reinterpret_cast<UnkRedenkiSwarm_ovb0084*>(self), &from, reinterpret_cast<CVector2D*>(&to), &scratch, flag))
            return false;
    }

    UnkRedenkiPath_l652f9c* route = reinterpret_cast<UnkRedenkiPath_l652f9c*>(scratch.path);
    if (!(route->Count() >= 2))
        return false;

    f32 step = g_unk_7101a5aee0 * 0.95f * 1.75f;
    *scale = step;

    // The rings needed for `count` members: 1, 4, 9, ... (n * n reaches count).
    u32 rings = count;
    if (count != 0) {
        rings = 1;
        u32 total = 1;
        while (total < count) {
            total = 2 * rings + 1 + total;
            ++rings;
        }
    }

    f32 reach = step * rings;
    const Vector3 a = *route->Point(0)->Position();
    f32 far = reach + 100.0f;
    const Vector3 leg = *route->Point(1)->Position() - a;
    f32 length = Length_l652f9c(leg);

    bool missing = true;
    Vector3 point(0.0f, 0.0f, 0.0f);
    if (far <= length && reach <= length) {
        f32 inverse = 1.0f / length;
        *dir = Vector3(-(leg.x * inverse), -(leg.y * inverse), -(leg.z * inverse));
        point = a + leg * inverse * far;
        missing = false;
    }

    Vector3 end(0.0f, 0.0f, 0.0f);
    if (!missing) {
        *pos = point;
        end = *dir * reach + *pos;
        if (Fits_l652f9c(pos, end, *scale, rings, dir, steps))
            return true;
        return FromStart_l652f9c(route, reinterpret_cast<const Vector3&>(start), reach, *scale, rings, pos, dir, steps, end);
    }
    return FromStart_l652f9c(route, reinterpret_cast<const Vector3&>(start), reach, *scale, rings, pos, dir, steps, end);
}
