// behaviortree::CComputeTargetPositionAction: drops a probe straight down from the target onto the navigation
// mesh and stores the floor point it hits (or a point 200 units to one side) under the name at +0x30; without a
// hit, reports whether a non-zero position is stored there already. Names and layouts are placeholders.
#include "base/global/CRntVector.h"
#include "base/math/CVector.h"
#include "base/math/UnkZeroVector3.h"
#include "game/CCharClassAIComponent.h"
#include "game/CCharacterMovement.h"
#include "game/UnkActor.h"
#include "game/UnkNavMeshManager.h"
#include "game/UnkTU0.h"
#include "game/UnkTU2577.h"
#include "game/behaviortree/CBehavior.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;

struct UnkObjMgrB_b189;
struct UnkRecB_b189;
struct UnkObjB_b189;

bool fn_71002b106c(UnkNavMesh* mesh, u16 cell_id, u8 side, u32 cell_flags, u32 neighbour_flags, u32* reason);
bool fn_7100ee2bd8(UnkObjMgrB_b189* self, base::global::CRntVector<UnkRecB_b189*>* out, const base::math::CVector2D* pos,
                   u32 mask, UnkObjB_b189* skip);
void fn_7100395600(UnkSelf* behavior, void* record, const CVector3D* value);

struct UnkNavAgent_l37dbc8 {
    u8 pad_0x0[0x218];
    u32 field_0x218;  // neighbour flags
    u8 pad_0x21c[0xc];
    u32 field_0x228;  // cell flags
};

struct UnkAIComponent_l37dbc8 {
    u8 pad_0x0[0x1610];
    UnkNavAgent_l37dbc8* agent;  // 0x1610
};

struct UnkSubAreaRecord_l37dbc8 {
    u64 key;
};

struct UnkSubAreaManager_l37dbc8 {
    u8 pad_0x0[0x3f0];
    UnkSubAreaRecord_l37dbc8* current;  // 0x3f0
};

struct UnkComputeTargetPositionAction_l37dbc8 {
    u8 pad_0x0[0x18];
    UnkActor* actor;  // 0x18
    u8 pad_0x20[0x10];
    u8 target[8];  // 0x30, the name the position is stored under
};

struct UnkSweepPoint_l37dbc8 {
    f32 x;
    f32 y;
    UnkSweepPoint_l37dbc8(f32 x_, f32 y_) : x(x_), y(y_) {}
};

// The actor's x and y, copied word by word as base::math::Vector3 copies.
struct UnkActorPos2_l37dbc8 {
    f32 x, y;
    explicit UnkActorPos2_l37dbc8(const UnkActor* a) {
        ((a_u32*)this)[0] = ((const a_u32*)&a->field_0x44)[0];
        ((a_u32*)this)[1] = ((const a_u32*)&a->field_0x54)[0];
    }
};

struct UnkSweep_l37dbc8 {
    UnkSweepPoint_l37dbc8 start;
    UnkSweepPoint_l37dbc8 end;
    UnkSweepPoint_l37dbc8 delta;
    UnkSweep_l37dbc8(const UnkSweepPoint_l37dbc8& s, const UnkSweepPoint_l37dbc8& e)
        : start(s), end(e), delta(e.x - s.x, e.y - s.y) {}
};

struct UnkSweepHit_l37dbc8 {
    u16 cell;
    u8 side;
    CVector3D point;  // 0x4
    f32 field_0x10[3];
    CVector3D normal;  // 0x1c
    f32 field_0x28[2];
    UnkSweepHit_l37dbc8()
        : cell(0xffff), side(0xff), point{0.0f, 0.0f, 0.0f}, field_0x10{0.0f, 0.0f, 0.0f},
          normal{0.0f, 0.0f, 0.0f}, field_0x28{0.0f, 0.0f} {}
};

static inline UnkNavMeshManager* NavMeshManager() {
    UnkNavMeshManager* manager = g_unk_71726a4510;
    if (!manager) {
        manager = static_cast<UnkNavMeshManager*>(AllocateObject(0x62ec8, 0x3f));
        fn_7100ebf278(manager);
        g_unk_71726a4510 = manager;
    }
    return manager;
}

static inline UnkSubAreaManager_l37dbc8* SubAreaManager() {
    UnkManager* manager = g_unk_7101d47360;
    if (!manager) {
        manager = static_cast<UnkManager*>(AllocateObject(0xae8, 0x3f));
        fn_7100ee1f34(manager);
        g_unk_7101d47360 = manager;
    }
    return reinterpret_cast<UnkSubAreaManager_l37dbc8*>(manager);
}

static inline bool NearlyEqual(f32 a, f32 b) {
    return !(a - 0.001f > b) && !(a + 0.001f < b);
}

bool fn_710037dbc8(UnkComputeTargetPositionAction_l37dbc8* self) {
    UnkAIComponent_l37dbc8* ai =
        self->actor ? static_cast<UnkAIComponent_l37dbc8*>(self->actor->field_0x240) : nullptr;
    UnkActor* target = fn_7100d7c990(self->actor);
    if (!target)
        return false;

    UnkSelf* behavior = reinterpret_cast<UnkSelf*>(self);
    UnkNavMeshManager* navmesh = NavMeshManager();
    f32 width = fn_7100977bec(reinterpret_cast<UnkFlagged*>(target->field_0x200));
    UnkActorPos2_l37dbc8 pos(target);
    u32 flags = fn_7100413fd0(reinterpret_cast<UnkSource_7100286798*>(ai->agent));
    UnkSweepHit_l37dbc8 hit;
    UnkSweepPoint_l37dbc8 start(pos.x, pos.y);
    UnkSweepPoint_l37dbc8 end(start.x + 0.0f, start.y - 1000.0f);
    UnkSweep_l37dbc8 sweep(start, end);
    if (fn_7100ebfa7c(navmesh, reinterpret_cast<const UnkSweep2D*>(&sweep), reinterpret_cast<Result*>(&hit), width,
                      flags, -1.0f)) {
        UnkNavAgent_l37dbc8* agent = ai->agent;
        u32 reason = 0;
        if (fn_71002b106c(navmesh->navmesh, hit.cell, hit.side, agent->field_0x228, agent->field_0x218, &reason)) {
            const CVector3D& n = hit.normal;
            if (n.x * 0.0f + n.y * 1.0f + n.z * 0.0f > 0.9f) {
                fn_7100395600(behavior, self->target, &hit.point);
                return true;
            }
        } else {
            CVector3D right = {hit.point.x + 200.0f, hit.point.y + 0.0f, hit.point.z + 0.0f};
            CVector3D left = {hit.point.x - 200.0f, hit.point.y, hit.point.z};
            bool sameArea = false;
            if (SubAreaManager()->current) {
                base::global::CRntVector<UnkRecB_b189*> found(0xf);
                UnkSubAreaManager_l37dbc8* areas = SubAreaManager();
                CVector2D at;
                fn_710007b430(&at, &right);
                if (fn_7100ee2bd8(reinterpret_cast<UnkObjMgrB_b189*>(areas), &found, &at, 4, nullptr)) {
                    for (UnkRecB_b189 **it = found.data, **end = it + found.count; it != end; ++it) {
                        if (reinterpret_cast<UnkSubAreaRecord_l37dbc8*>(*it)->key ==
                            SubAreaManager()->current->key) {
                            sameArea = true;
                            break;
                        }
                    }
                }
                found.Free();
            }
            fn_7100395600(behavior, self->target, sameArea ? &right : &left);
            return true;
        }
    }

    CVector3D stored = {0.0f, 0.0f, 0.0f};
    if (!CBehavior_LoadVector3DValue(behavior, self->target, &stored))
        return false;
    return !NearlyEqual(stored.x, g_unk_710164779c.x) || !NearlyEqual(stored.y, g_unk_710164779c.y) ||
           !NearlyEqual(stored.z, g_unk_710164779c.z);
}
