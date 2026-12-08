// CShakernautAIComponent unit: walks a distance along the navmesh sides from a point, side by side round
// the cell corners, while each next side keeps facing the owner's movement direction. Names and layouts
// are placeholders.
#include "base/math/CVector.h"
#include "base/math/UnkSegment2D.h"
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CCharClassAIComponent.h"
#include "game/UnkNavMeshCallback.h"
#include "game/UnkNavMeshCell.h"
#include "game/UnkNavMeshHits.h"
#include "game/UnkNavMeshManager.h"
#include "game/UnkTU362.h"
#include "game/UnkVec2f_A5.h"
#include "game/navmesh/CNavMesh.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;
using base::reflection::ReflectedObject;

struct UnkEnemyMovement_A5;
UnkVec2f_A5 fn_71010c9a1c(UnkEnemyMovement_A5* self);

struct UnkNavMeshSideSegment;

// As src/game/UnkDirectionFilter.cpp lays it out.
struct UnkDirectionFilter {
    s32 mode;
    f32 threshold;
    CVector3D direction;
};

struct UnkAIHolder_l6b17d0 {
    u8 pad_0x0[0x10];
    ReflectedObject* char_class;  // 0x10
};

struct UnkOwner_l6b17d0 {
    u8 pad_0x0[0x218];
    UnkEnemyMovement_A5* movement;  // 0x218
    u8 pad_0x220[0x20];
    UnkAIHolder_l6b17d0* ai;  // 0x240
};

struct UnkShakernaut_l6b17d0 {
    u8 pad_0x0[0x30];
    UnkOwner_l6b17d0* owner;  // 0x30
};

// A hit list with room for 16 hits, emptied when it goes.
struct UnkNavMeshHitList_l6b17d0 {
    UnkNavMeshHits hits;
    u8 storage[16 * sizeof(UnkNavMeshHit)];

    UnkNavMeshHitList_l6b17d0() { hits.count = 0; }
    ~UnkNavMeshHitList_l6b17d0() {
        for (u64 i = 0; i < hits.count; ++i)
            hits.items()[i].~UnkNavMeshHit();
    }
};

static inline UnkNavMeshManager* NavManager_l6b17d0() {
    if (!g_unk_71726a4510) {
        UnkNavMeshManager* m = static_cast<UnkNavMeshManager*>(AllocateObject(0x62ec8, 0x3f));
        fn_7100ebf278(m);
        g_unk_71726a4510 = m;
    }
    return g_unk_71726a4510;
}

static inline const CVector2D& Vertex(UnkNavMesh* mesh, u16 index) {
    return *reinterpret_cast<const CVector2D*>(CNavMesh_GetVertex(mesh, index));
}

// The side next to `side` round the cell's corner, for a walker 100 units wide either way.
static inline bool NextSide(UnkNavMesh* mesh, u16 cell, u8 side, bool forward, u32 flags, u16* next_cell,
                            u8* next_side) {
    CVector2D widths = {100.0f, 100.0f};
    return fn_710027c460(mesh, cell, side, forward, &widths, flags, next_cell, next_side);
}

bool fn_71006b17d0(UnkShakernaut_l6b17d0* self, bool forward, const CVector2D* from, f32* distance) {
    UnkNavMeshManager* manager = NavManager_l6b17d0();
    CVector2D point = {from->x, from->y};
    UnkVec2f_A5 dir = fn_71010c9a1c(self->owner->movement);
    UnkNavMesh* mesh = NavManager_l6b17d0()->navmesh;
    u16 start_cell = CNavMesh_FindCellIndexAtPoint(mesh, &point, 0);

    UnkNavMeshHitList_l6b17d0 list;
    bool found;
    {
        UnkDirectionFilter up;
        up.mode = 0;
        up.threshold = -1.0f;
        up.direction.x = 0.0f;
        up.direction.y = 1.0f;
        up.direction.z = 0.0f;
        UnkNavMeshCallback<bool, u16, u8, void*, void*, u64, u32, u32> filter = {};
        UnkNavMeshCallback<s32, UnkNavMeshSideSegment*> verdict = {};
        found = fn_710027b780(mesh, &point, 0, 0, 0, 0, &up, &list.hits, filter, verdict);
    }
    if (!found)
        return false;
    u8 side = list.hits.At(0).side;

    f32 x = point.x;
    f32 y = point.y;
    u16 cell = start_cell;
    while (*distance > 0.0f) {
        if (start_cell == 0xffff)
            return false;
        UnkNavMeshSidePair pair = fn_71002afe60(fn_710027a33c(manager->navmesh, cell), &side);
        UnkSegment2D seg(Vertex(manager->navmesh, pair.a), Vertex(manager->navmesh, pair.b));
        const CVector2D& end = forward ? seg.end : seg.start;
        f32 dx = end.x - x;
        f32 dy = end.y - y;
        f32 length = sqrtf(dx * dx + dy * dy);
        if (length >= *distance)
            break;
        *distance -= length;

        ReflectedObject* object = self->owner->ai->char_class;
        ReflectedObject* char_class =
            object && fn_710009d50c(object->refl_GetDynamicClass(), fn_7100408b2c()) ? object : nullptr;
        u32 flags = fn_7100413fd0(reinterpret_cast<UnkSource_7100286798*>(char_class));
        u16 next_cell;
        u8 next_side;
        if (NextSide(manager->navmesh, cell, side, forward, flags, &next_cell, &next_side)) {
            side = next_side;
            cell = next_cell;
            UnkNavMeshSidePair next = fn_71002afe60(fn_710027a33c(manager->navmesh, cell), &side);
            UnkSegment2D next_seg(Vertex(manager->navmesh, next.a), Vertex(manager->navmesh, next.b));
            const CVector2D& begin = forward ? next_seg.start : next_seg.end;
            x = begin.x;
            y = begin.y;
            UnkVec2Result normal = fn_7100125e78(&next_seg);
            if (!(normal.x * dir.x + normal.y * dir.y > 0.99f))
                return false;
        }
    }
    return true;
}
