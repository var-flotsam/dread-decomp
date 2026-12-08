// CRedenkiSwarmControllerComponent's unit: finds a route from the target to the swarm's goal and places the
// swarm on it: a point `reach` (+100) along the route's first leg, else the target's own position; the
// navigation probe (fn_7100652df0) decides. Names and layouts are placeholders.
#include <math.h>
#include "base/math/CVector.h"
#include "game/CFlockingSwarmControllerComponent.h"
#include "game/CRedenkiSwarmControllerComponent.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU1161.h"
#include "game/UnkTU2553.h"
#include "game/UnkVec3Result.h"
#include "game/navmesh/SNavMeshPath.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;

struct UnkObject_71002ad0dc;
struct UnkParent_71007455dc;
struct UnkNavPoint_l652df0;

extern f32 g_unk_7101a5aee0;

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
    virtual const CVector3D* Position();  // 0x18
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

bool fn_7100652f9c(UnkRedenkiSwarm_l652f9c* self, UnkParent_71007455dc* target, u32 count, CVector3D* pos,
                   CVector3D* dir, f32* scale, u32* steps) {
    CVector2D goal2;
    UnkRedenkiScratch_ovb0084 scratch;
    UnkVec3Result start = fn_7100745e24(target);
    {
        UnkVec3Result goal = fn_710064fef8(reinterpret_cast<UnkSwarmHold_b66a4*>(self));
        fn_710007b430(&goal2, reinterpret_cast<const CVector3D*>(&goal));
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
        CVector2D to = goal2;
        if (!fn_710073cbe4(reinterpret_cast<UnkRedenkiSwarm_ovb0084*>(self), &from, &to, &scratch, flag))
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
        u32 odd = 3;
        while (total < count) {
            total += odd;
            rings++;
            odd += 2;
        }
    }

    f32 reach = step * rings;
    const CVector3D* a = route->Point(0)->Position();
    f32 far = reach + 100.0f;
    f32 ax = a->x;
    f32 ay = a->y;
    f32 az = a->z;
    const CVector3D* b = route->Point(1)->Position();
    f32 dx = b->x - ax;
    f32 dy = b->y - ay;
    f32 dz = b->z - az;
    f32 len = sqrtf(dx * dx + dy * dy + dz * dz);

    bool along = false;
    f32 px = 0.0f;
    f32 py = 0.0f;
    f32 pz = 0.0f;
    if (far <= len && reach <= len) {
        f32 inv = 1.0f / len;
        f32 nx = dx * inv;
        f32 ny = dy * inv;
        f32 nz = dz * inv;
        dir->x = -nx;
        dir->y = -ny;
        dir->z = -nz;
        px = ax + far * nx;
        py = ay + far * ny;
        pz = az + far * nz;
        along = true;
    }

    CVector3D end = {0.0f, 0.0f, 0.0f};
    if (along) {
        pos->x = px;
        pos->y = py;
        pos->z = pz;
        end.x = reach * dir->x + px;
        end.y = reach * dir->y + py;
        end.z = reach * dir->z + pz;
        if (fn_7100652df0(reinterpret_cast<const UnkNavPoint_l652df0*>(pos),
                          reinterpret_cast<const UnkNavPoint_l652df0*>(&end), *scale, rings,
                          reinterpret_cast<const UnkNavPoint_l652df0*>(dir), steps))
            return true;
    }

    pos->x = start.x;
    pos->y = start.y;
    pos->z = start.z;
    const CVector3D* first = route->Point(0)->Position();
    const CVector3D* second = route->Point(1)->Position();
    f32 bx = first->x - second->x;
    f32 by = first->y - second->y;
    f32 bz = first->z - second->z;
    dir->x = bx;
    dir->y = by;
    dir->z = bz;
    f32 blen = sqrtf(bx * bx + by * by + bz * bz);
    dir->x /= blen;
    dir->y /= blen;
    dir->z /= blen;
    end.x = reach * dir->x + pos->x;
    end.y = reach * dir->y + pos->y;
    end.z = reach * dir->z + pos->z;
    return fn_7100652df0(reinterpret_cast<const UnkNavPoint_l652df0*>(pos),
                         reinterpret_cast<const UnkNavPoint_l652df0*>(&end), *scale, rings,
                         reinterpret_cast<const UnkNavPoint_l652df0*>(dir), steps);
}
