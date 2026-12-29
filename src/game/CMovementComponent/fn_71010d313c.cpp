// CMovementComponent unit: probes the navigation mesh (fn_7100ebfa7c) along the segment from the owner's
// position (+0x44/+0x54) in the horizontal direction of dir, reach long; on a hit stores the point found and
// the cell and side. Returns whether it hit.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/global/CRntVector.h"
#include "base/math/CVector.h"
#include "base/math/UnkPlainPoint2D.h"
#include "game/UnkActor.h"
#include "game/UnkNavMeshManager.h"
#include "game/UnkNavProbeResult.h"
#include "game/UnkXformNode.h"
#include "game/navmesh/UnkNavProbeSegment.h"
#include "types.h"

struct Result;

struct UnkProbeMovement_l0d313c {
    u8 pad_0x0[0x30];
    UnkActor* owner;  // 0x30
};

// Copies word by word, as base::math::Vector3 does.
struct UnkProbeStart_l0d313c {
    f32 x, y;
    explicit UnkProbeStart_l0d313c(const UnkActor* a) {
        ((a_u32*)this)[0] = ((const a_u32*)&a->field_0x44)[0];
        ((a_u32*)this)[1] = ((const a_u32*)&a->field_0x54)[0];
    }
};

using base::math::CVector3D;

static inline UnkNavMeshManager* NavMeshManager() {
    UnkNavMeshManager* manager = g_unk_71726a4510;
    if (!manager) {
        manager = static_cast<UnkNavMeshManager*>(AllocateObject(0x62ec8, 0x3f));
        fn_7100ebf278(manager);
        g_unk_71726a4510 = manager;
    }
    return manager;
}

// NON_MATCHING(minor): the same instructions in another order or with other registers; passes tools/equiv_test.py.
bool fn_71010d313c(UnkProbeMovement_l0d313c* self, const CVector3D* dir, CVector3D* out_point,
                   u16* out_cell, u8* out_side, f32 reach, f32 limit) {
    UnkActor* o = self->owner;
    UnkProbeStart_l0d313c pos(o);
    f32 len = sqrtf(dir->x * dir->x + dir->y * dir->y + dir->z * dir->z);
    f32 inv = 1.0f / (len + 0.0001f);
    f32 ny = dir->y * inv;
    f32 nx = dir->x * inv;
    UnkPlainPoint2D start(pos.x, pos.y);
    UnkPlainPoint2D end(nx * reach + start.x, ny * reach + start.y);
    UnkNavProbeSegment segment(start, end);
    UnkNavProbeResult result;
    bool hit = fn_7100ebfa7c(NavMeshManager(), reinterpret_cast<const UnkSweep2D*>(&segment), reinterpret_cast<Result*>(&result),
                             limit, 0, -1.0f);
    if (hit) {
        const f32* p = &result.points[0].x;
        out_point->x = p[0];
        out_point->y = p[1];
        out_point->z = p[2];
        *out_cell = result.cell;
        *out_side = result.side;
    }
    return hit;
}
