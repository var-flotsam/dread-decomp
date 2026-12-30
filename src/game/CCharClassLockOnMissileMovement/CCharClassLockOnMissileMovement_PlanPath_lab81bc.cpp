// CCharClassLockOnMissileMovement's unit: plans the lock-on missile's path to its target. The positions to fly
// through start at the missile, follow the navigation mesh when it has a path (weaving from side to side along long
// stretches) and otherwise go straight to the target.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/math/CVector.h"
#include "game/CCharClassLockOnMissileMovement.h"
#include "game/UnkNavCallback.h"
#include "game/UnkNavMeshManager.h"
#include "game/UnkTU2568.h"
#include "game/UnkTU357.h"
#include "game/UnkVec3fOps.h"
#include "game/navmesh/SNavMeshPath.h"
#include "reflected/CLockOnMissileMovement/CTunableLockOnMissileMovement.h"
#include "types.h"

using base::global::CRntVector;
using base::math::CVector2D;
using base::math::CVector3D;
using base::math::Vector3;

u32 fn_7100ab9a1c(char* p0);         // whether the target still has a position
Vector3 fn_7100ab9884(char* target);  // the target's position
void fn_7100ab9454();

struct UnkPathPoint_lab81bc {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual const Vector3* GetPosition();
};

struct UnkPathPoints_lab81bc {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual u32 GetCount();
    virtual UnkPathPoint_lab81bc* GetPoint(u32 index);
};

struct UnkPath_lab81bc {
    u8 pad_0x0[0x10];
    u8 points[0x8];  // 0x10: a UnkPathPoints_lab81bc

    UnkPathPoints_lab81bc* Points() { return reinterpret_cast<UnkPathPoints_lab81bc*>(points); }
};

struct UnkMissileTarget_lab81bc {
    u8 pad_0x0[0x14];
    bool field_0x14;
    u8 pad_0x15[0x3];
};

struct UnkMissile_lab81bc {
    u8 pad_0x0[0x30];
    UnkActor_7100286798* owner;  // 0x30
    u8 pad_0x38[0x62c - 0x38];
    Vector3 direction;  // 0x62c
    u8 pad_0x638[0x644 - 0x638];
    Vector3 position;  // 0x644
    u8 pad_0x650[0x65c - 0x650];
    u32 next;   // 0x65c: the position it flies to
    f32 angle;  // 0x660
    u8 pad_0x664[0x678 - 0x664];
    u32 flags;  // 0x678: bit 0, the first side it weaves to; bit 1, start a quarter turn on
    u8 pad_0x67c[0x810 - 0x67c];
    UnkMissileTarget_lab81bc target;  // 0x810
    u8 pad_0x828[0x830 - 0x828];
    CRntVector<Vector3> positions;  // 0x830
    u8 pad_0x858[0x868 - 0x858];
    bool lost;  // 0x868: there is no target to fly to
    u8 pad_0x869[0x870 - 0x869];
    UnkPath_lab81bc path;  // 0x870
};
static_assert(__builtin_offsetof(UnkMissile_lab81bc, positions) == 0x830, "layout");
static_assert(__builtin_offsetof(UnkMissile_lab81bc, path) == 0x870, "layout");

struct UnkMissileNavQuery_lab81bc {
    UnkNavCallback field_0x0;
    UnkNavCallback field_0x10;
    UnkNavCallback field_0x20;
    u8 pad_0x30[0x188];
};
static_assert(sizeof(UnkMissileNavQuery_lab81bc) == 0x1b8, "layout");

static inline UnkNavMeshManager* NavManager() {
    UnkNavMeshManager* manager = g_unk_71726a4510;
    if (!manager) {
        manager = static_cast<UnkNavMeshManager*>(AllocateObject(0x62ec8, 0x3f));
        fn_7100ebf278(manager);
        g_unk_71726a4510 = manager;
    }
    return manager;
}

static inline bool HasPosition(UnkMissileTarget_lab81bc* target) {
    return fn_7100ab9a1c(reinterpret_cast<char*>(target)) & 1;
}

static inline bool IsNearZero(const Vector3& v) {
    return v.x - 0.001f <= 0.0f && v.x + 0.001f >= 0.0f && v.y - 0.001f <= 0.0f && v.y + 0.001f >= 0.0f &&
           v.z - 0.001f <= 0.0f && v.z + 0.001f >= 0.0f;
}

static inline Vector3 Scaled(f32 scale, const Vector3& v) {
    return Vector3(scale * v.x, scale * v.y, scale * v.z);
}

// Adds a position at the end, growing the list by its step when it is full.
inline void AddPosition_lab81bc(CRntVector<Vector3>& positions, const Vector3& position) {
    u32 n = positions.count;
    const u32 old_capacity = positions.capacity;
    u32 capacity = old_capacity;
    if (old_capacity <= n && positions.step != 0)
        capacity = positions.GrownCapacity(n);
    if ((s32)n >= (s32)capacity)
        for (;;) {
        }
    Vector3* data;
    if (old_capacity < capacity) {
        positions.Reserve(capacity);
        data = positions.data;
        n = positions.count;
    } else {
        data = positions.data;
    }
    new (&data[n]) Vector3(position);
    ++positions.count;
}

void fn_7100ab81bc(char* movement) {
    UnkMissile_lab81bc* self = reinterpret_cast<UnkMissile_lab81bc*>(movement);
    self->positions.Clear();
    UnkMissileTarget_lab81bc* target = &self->target;
    const Vector3 goal = fn_7100ab9884(reinterpret_cast<char*>(target));
    if (!HasPosition(target) || __builtin_isnan(goal.x) || __builtin_isnan(goal.y) || __builtin_isnan(goal.z) ||
        IsNearZero(goal)) {
        self->lost = true;
        return;
    }

    self->next = 1;
    self->angle = self->flags & 2 ? 1.5707964f : 0.0f;
    if (!HasPosition(target) || !self->owner)
        return;

    const auto* tunable = reinterpret_cast<const CLockOnMissileMovement::CTunableLockOnMissileMovement*>(
        &g_tunable_lock_on_missile_movement);
    const Vector3 position = self->position;
    const Vector3 ahead = Scaled(tunable->fStabalizingDistance, self->direction) + position;
    UnkPath_lab81bc* path = &self->path;
    fn_71002adc8c(path);
    AddPosition_lab81bc(self->positions, position);

    UnkMissileNavQuery_lab81bc missile_query;
    UnkNavQuery* query = reinterpret_cast<UnkNavQuery*>(&missile_query);
    fn_710028659c(query);
    InitNavQueryFromActor(reinterpret_cast<UnkStruct_7100286798*>(&missile_query), self->owner);
    CVector2D end;
    fn_710007b430(&end, reinterpret_cast<const CVector3D*>(&ahead));
    fn_7100286920(query, &end, 0xffff, 0xff);
    fn_710007b430(&end, reinterpret_cast<const CVector3D*>(&goal));
    fn_7100286964(query, &end, 0xffff, nullptr);
    missile_query.field_0x20.ctx = self;
    missile_query.field_0x20.fn = reinterpret_cast<void*>(&fn_7100ab9454);
    if (self->target.field_0x14 && fn_7100ebfa6c(NavManager(), query, path)) {
        UnkPathPoints_lab81bc* points = path->Points();
        Vector3 last(0.0f, 0.0f, 0.0f);
        bool first = true;
        for (u32 i = 0; i < points->GetCount(); ++i) {
            const Vector3 point = *points->GetPoint(i)->GetPosition();
            if (tunable->bSwarmMovement) {
                if (!first) {
                    // Weaves along the stretch from the last point, a step at a time.
                    const Vector3 stretch = point - last;
                    f32 remaining = Length(stretch);
                    const Vector3 forward = Normalized(stretch);
                    const f32 step = tunable->fEdgeCrossingDistance;
                    const Vector3 side = Cross(Vector3(0.0f, 0.0f, 1.0f), forward);
                    f32 offset = tunable->fDistanceFromPath * (self->flags & 1 ? 1.0f : -1.0f);
                    while (remaining > step) {
                        last = forward * tunable->fEdgeCrossingDistance + last;
                        remaining -= step;
                        AddPosition_lab81bc(self->positions, last + side * -offset);
                        offset = -offset;
                    }
                }
                first = false;
                last = point;
            }
            AddPosition_lab81bc(self->positions, point);
        }
    } else {
        AddPosition_lab81bc(self->positions, ahead);
        AddPosition_lab81bc(self->positions, goal);
    }
    fn_7100286624(reinterpret_cast<UnkStruct_7100286624*>(&missile_query));
}
