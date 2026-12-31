// build-flags: debug-info
// CRedenkiSwarmControllerComponent's unit (977): leads the swarm's path on from a group: moves the point the group
// heads for back to where it is, drops the later points, lets the path run on backwards (fn_7100656f3c) and
// then takes it to the target the way `mode` says.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/math/CVectorOps.h"
#include "game/CRedenkiSwarmControllerComponent.h"
#include "game/SLogicPathNode.h"
#include "game/UnkVec3Result.h"
#include "game/UnkZeroVec_b0012.h"
#include "types.h"

using base::math::CVector3D;

struct UnkPathPointVec;
struct UnkPathPoint_l4e1d14;
struct UnkRedenkiPath_ovb0084;
struct UnkRedenkiSwarm;
struct UnkRedenkiSwarm_ovb0084;
struct UnkTunedSwarm_l657a04;

extern s32 g_unk_7101a5aeec;
extern f32 g_unk_7101a5aef4;

// A point of the path (0x20 bytes).
struct UnkPathPoint_l657478 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual const CVector3D& Position();  // 0x18

    CVector3D position;  // 0x8
    f32 field_0x14;
    u8 pad_0x18[8];
};
static_assert(sizeof(UnkPathPoint_l657478) == 0x20, "UnkPathPoint_l657478 layout");

struct UnkPath_l657478 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual u32 Count();                          // 0x28
    virtual UnkPathPoint_l657478* Point(u32 i);  // 0x30

    UnkPathPoint_l657478* points;  // 0x8
};

struct UnkGroupKey_l657478 {
    u32 area;
    u32 index;
};

static inline u32 PointOf_l657478(UnkGroupKey_l657478 key) { return key.index; }

struct UnkPathGroup_l657478 {
    u8 pad_0x0[0x50];
    UnkGroupKey_l657478 nextNode;  // 0x50
    u8 pad_0x58[0x64 - 0x58];
    f32 distance;  // 0x64: to that node
};

struct UnkPathTuning_l657478 {
    u8 pad_0x0[0x458];
    f32 radius;  // 0x458
    u8 pad_0x45c[0x484 - 0x45c];
    f32 runOn;  // 0x484
};

struct UnkPathSwarm_l657478 {
    void** vtable;
    u8 pad_0x8[0x395 - 0x8];
    bool moving;  // 0x395
    u8 pad_0x396[0x560 - 0x396];
    UnkPathTuning_l657478* tuning;  // 0x560

    f32 PointValue() { return reinterpret_cast<f32 (*)(UnkPathSwarm_l657478*)>(vtable[0x2d8 / 8])(this); }

    // Runs the path on along `way` until `distance` is used up.
    void RunOn(UnkPath_l657478* path, const UnkVec3Result& way, const f32& distance, bool* blocked,
               const UnkZeroVec_b0012& offset, f32 radius, f32 limit) {
        fn_7100656f3c(reinterpret_cast<UnkDaivoSwarm_b0012*>(this), reinterpret_cast<UnkSwarmPath_b0012*>(path), &way,
                      radius, limit, &distance, blocked, &offset);
    }
};

// Leads the path to the target without a sharp turn.
bool fn_7100657a04(UnkTunedSwarm_l657a04* self, UnkRedenkiPath_ovb0084* path, const CVector3D* target, f32 radius,
                   f32 limit, bool* blocked, bool flag);

inline f32 StepDistance_l657478(const UnkVec3Result& a, const CVector3D& b) {
    return fabsf(a.x - b.x) + fabsf(a.y - b.y) + fabsf(a.z - b.z);
}

// `v` scaled by `s`.
static inline CVector3D Scaled(const CVector3D& v, f32 s) {
    CVector3D result;
    result.x = v.x * s;
    result.y = v.y * s;
    result.z = v.z * s;
    return result;
}

inline UnkVec3Result ToResult_l657478(const CVector3D& v) { return UnkVec3Result(v.x, v.y, v.z); }

bool fn_7100657478(UnkRedenkiSwarm* swarm, void* a, void* b, u32 mode, void* d, f32 distance, void* e, void* f,
                   void* g, bool flag) {
    UnkPathSwarm_l657478* self = reinterpret_cast<UnkPathSwarm_l657478*>(swarm);
    const CVector3D* target = static_cast<const CVector3D*>(a);
    const UnkPathGroup_l657478* group = static_cast<const UnkPathGroup_l657478*>(b);
    UnkPath_l657478* path = static_cast<UnkPath_l657478*>(d);
    u32* targetPoint = static_cast<u32*>(e);
    bool* blocked = static_cast<bool*>(f);
    u32* lastPoint = static_cast<u32*>(g);
    f32 left = distance;

    // The point the group heads for moves back to the group.
    const u32 index = PointOf_l657478(group->nextNode);
    const CVector3D& from = path->Point(index - 1)->Position();
    const CVector3D back = base::math::Normalized(from - path->Point(index)->Position());
    UnkPathPoint_l657478* point = &path->points[index];
    UnkVec3Result at = ToResult_l657478(path->Point(index)->Position() + Scaled(back, group->distance));
    if (StepDistance_l657478(at, path->Point(index - 1)->Position()) < 3.0f)
        at = ToResult_l657478(path->Point(index)->Position() + Scaled(Scaled(back, group->distance), 0.5f));
    fn_71010590c0(reinterpret_cast<UnkPathPoint_l4e1d14*>(point), &at);
    point->field_0x14 = self->PointValue();
    self->moving = true;

    const u32 count = path->Count();
    for (u32 i = index + 1; i < count; ++i)
        fn_7101059a58(reinterpret_cast<UnkPathPointVec*>(path), index + 1);

    const f32 limit = self->tuning->radius;
    const f32 radius = limit * 2.0f;
    *blocked = false;
    if (distance > 0.0f) {
        UnkZeroVec_b0012 offset;
        const UnkVec3Result way = ToResult_l657478(-back);
        self->RunOn(path, way, left, blocked, offset, radius, limit);
        if (*blocked) {
            *lastPoint = path->Count() - 1;
            return true;
        }
    }

    switch (mode) {
    case 0:
        if (!fn_7100658310(reinterpret_cast<UnkRedenkiSwarm_ovb0084*>(self),
                           reinterpret_cast<UnkRedenkiPath_ovb0084*>(path), target, flag))
            return false;
        break;
    case 1:
        if (!fn_7100657a04(reinterpret_cast<UnkTunedSwarm_l657a04*>(self),
                           reinterpret_cast<UnkRedenkiPath_ovb0084*>(path), target, radius, limit, blocked, flag))
            return false;
        break;
    case 2: {
        f32 left = g_unk_7101a5aef4;
        UnkZeroVec_b0012 offset;
        const UnkVec3Result way = ToResult_l657478(-back);
        self->RunOn(path, way, left, blocked, offset, radius, limit);
        if (*blocked) {
            *lastPoint = path->Count() - 1;
            return true;
        }
        if (!(g_unk_7101a5aef4 - left > 100.0f))
            return false;
        break;
    }
    default:
        return false;
    }

    // Past the target the path runs on the way it came there.
    *targetPoint = path->Count() - 1;
    const CVector3D& end = path->Point(*targetPoint)->Position();
    UnkVec3Result way = ToResult_l657478(end - path->Point(*targetPoint - 1)->Position());
    f32 rest = self->tuning->runOn;
    s32 steps = g_unk_7101a5aeec;
    while (steps > 0 && rest > 0.0f) {
        UnkZeroVec_b0012 offset;
        self->RunOn(path, way, rest, blocked, offset, radius, limit);
        const u32 n = path->Count() - 1;
        UnkPathPoint_l657478* last = &path->points[n];
        UnkPathPoint_l657478* previous = &path->points[n - 1];
        way = ToResult_l657478(previous->Position() - last->Position());
        --steps;
    }
    if (steps == 0 && rest > 10.0f)
        *blocked = true;
    *lastPoint = path->Count() - 1;
    return true;
}
