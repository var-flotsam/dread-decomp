// behaviortree::CComputeTargetPositionAction: drops a probe straight down from the target onto the navigation
// mesh and stores the floor point it hits (or a point 200 units to one side) under the name at +0x30; without a
// hit, reports whether a non-zero position is stored there already.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/math/CVectorOps.h"
#include "base/math/UnkZeroVector3.h"
#include "base/math/Vector3.h"
#include "game/CCharClassAIComponent.h"
#include "game/CCharacterMovement.h"
#include "game/UnkActor.h"
#include "game/UnkNavMeshManager.h"
#include "game/UnkSweep2D.h"
#include "game/UnkTU0.h"
#include "game/UnkTU2577.h"
#include "game/behaviortree/CBehavior.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;

bool fn_71002b106c(UnkNavMesh* mesh, u16 cell_id, u8 side, u32 cell_flags, u32 neighbour_flags, u32* reason);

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

// A sub-area record: its id comes first.
struct UnkSubAreaRecord_l37dbc8 {
    base::global::CStrId id;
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

// The actor's x and y, copied word by word as base::math::Vector3 copies.
struct UnkActorPos2_l37dbc8 {
    f32 x, y;
    explicit UnkActorPos2_l37dbc8(const UnkActor* a) {
        ((a_u32*)this)[0] = ((const a_u32*)&a->field_0x44)[0];
        ((a_u32*)this)[1] = ((const a_u32*)&a->field_0x54)[0];
    }
};

// What the sweep finds: no cell (0xffff) and no side (0xff) until then.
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

static inline UnkNavMeshManager* NavMeshManager_l37dbc8() {
    UnkNavMeshManager* manager = g_unk_71726a4510;
    if (!manager) {
        manager = static_cast<UnkNavMeshManager*>(AllocateObject(0x62ec8, 0x3f));
        fn_7100ebf278(manager);
        g_unk_71726a4510 = manager;
    }
    return manager;
}

static inline UnkSubAreaManager_l37dbc8* SubAreaManager_l37dbc8() {
    UnkManager* manager = g_unk_7101d47360;
    if (!manager) {
        manager = static_cast<UnkManager*>(AllocateObject(0xae8, 0x3f));
        fn_7100ee1f34(manager);
        g_unk_7101d47360 = manager;
    }
    return reinterpret_cast<UnkSubAreaManager_l37dbc8*>(manager);
}

// Whether the two points differ by more than the tolerance along some axis.
static inline bool Differ_l37dbc8(const CVector3D& a, const CVector3D& b) {
    return a.x - 0.001f > b.x || a.x + 0.001f < b.x || a.y - 0.001f > b.y || a.y + 0.001f < b.y ||
           a.z - 0.001f > b.z || a.z + 0.001f < b.z;
}

static inline bool IsCurrent_l37dbc8(const UnkRecB_b189* area) {
    return reinterpret_cast<const UnkSubAreaRecord_l37dbc8*>(area)->id == SubAreaManager_l37dbc8()->current->id;
}

bool fn_710037dbc8(UnkComputeTargetPositionAction_l37dbc8* self) {
    UnkAIComponent_l37dbc8* ai =
        self->actor ? static_cast<UnkAIComponent_l37dbc8*>(self->actor->field_0x240) : nullptr;
    UnkActor* target = fn_7100d7c990(self->actor);
    bool stored = false;
    if (target) {
        UnkSelf* behavior = reinterpret_cast<UnkSelf*>(self);
        UnkNavMeshManager* manager = NavMeshManager_l37dbc8();
        f32 width = fn_7100977bec(reinterpret_cast<UnkFlagged*>(target->field_0x200));
        UnkActorPos2_l37dbc8 pos(target);
        u32 flags = fn_7100413fd0(reinterpret_cast<UnkSource_7100286798*>(ai->agent));
        UnkSweepHit_l37dbc8 hit;
        UnkSweep2D sweep;
        sweep.start = CVector2D{pos.x, pos.y};
        sweep.end = sweep.start + CVector2D{0.0f, -1000.0f};
        sweep.delta = sweep.end - sweep.start;
        if (fn_7100ebfa7c(manager, &sweep, reinterpret_cast<Result*>(&hit), width, flags, -1.0f)) {
            u32 neighbour_flags = ai->agent->field_0x218;
            u32 cell_flags = ai->agent->field_0x228;
            UnkNavMesh* mesh = manager->navmesh;
            u32 reason = 0;
            if (fn_71002b106c(mesh, hit.cell, hit.side, cell_flags, neighbour_flags, &reason)) {
                if (base::math::Dot(hit.normal, CVector3D{0.0f, 1.0f, 0.0f}) > 0.9f) {
                    fn_7100395600(behavior, self->target, &hit.point);
                    stored = true;
                }
            } else {
                CVector3D right = hit.point + CVector3D{200.0f, 0.0f, 0.0f};
                CVector3D left = hit.point - CVector3D{200.0f, 0.0f, 0.0f};
                // The point to the right only counts inside the current sub-area.
                bool inside = false;
                if (SubAreaManager_l37dbc8()->current) {
                    base::global::CRntVector<UnkRecB_b189*> found(0xf);
                    UnkSubAreaManager_l37dbc8* areas = SubAreaManager_l37dbc8();
                    CVector2D at;
                    fn_710007b430(&at, &right);
                    if (fn_7100ee2bd8(reinterpret_cast<UnkObjMgrB_b189*>(areas), &found, &at, 4, nullptr)) {
                        bool done = false;
                        for (UnkRecB_b189 **it = found.data, **end = it + found.count; it != end && !done; ++it) {
                            done = IsCurrent_l37dbc8(*it);
                            if (done)
                                inside = true;
                        }
                    }
                    found.Free();
                }
                if (inside)
                    fn_7100395600(behavior, self->target, &right);
                else
                    fn_7100395600(behavior, self->target, &left);
                stored = true;
            }
        }
        if (!stored) {
            base::math::Vector3 value(0.0f, 0.0f, 0.0f);
            const CVector3D& point = reinterpret_cast<const CVector3D&>(value);
            if (CBehavior_LoadVector3DValue(behavior, self->target, reinterpret_cast<CVector3D*>(&value)) &&
                Differ_l37dbc8(point, g_unk_710164779c))
                stored = true;
        }
    }
    return stored;
}
