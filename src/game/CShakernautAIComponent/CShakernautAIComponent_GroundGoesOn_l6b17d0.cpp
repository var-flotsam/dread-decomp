// CShakernautAIComponent unit (tools/tu_map.py unit 1047): whether the ground goes on from a point for a distance.
// Walks along the navmesh sides from the side above the point, each followed to its next one, as long as they keep
// facing up as the owner's movement does; `distance` ends as what was left.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>
#include <new>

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

// The direction filter (src/game/UnkDirectionFilter.cpp) facing up; -1 takes every side.
struct UnkUpFilter_l6b17d0 {
    s32 mode;
    f32 threshold;
    CVector3D direction;
    u32 field_0x14;

    explicit UnkUpFilter_l6b17d0(f32 threshold_) : mode(0) {
        direction.x = 0.0f;
        direction.y = 1.0f;
        direction.z = 0.0f;
        threshold = threshold_;
    }
};

// A callback bound to nothing, in the layout of UnkNavMeshCallback; the original's class is passed by value.
struct UnkNoCallback_l6b17d0 {
    void* ctx;
    void (*fn)();

    UnkNoCallback_l6b17d0() : ctx(nullptr), fn(nullptr) {}
    UnkNoCallback_l6b17d0(const UnkNoCallback_l6b17d0& other) : ctx(other.ctx), fn(other.fn) {}
};

struct UnkShakernautAIHolder_l6b17d0 {
    u8 pad_0x0[0x10];
    ReflectedObject* char_class;  // 0x10
};

struct UnkShakernautOwner_l6b17d0 {
    u8 pad_0x0[0x218];
    UnkEnemyMovement_A5* movement;  // 0x218
    u8 pad_0x220[0x20];
    UnkShakernautAIHolder_l6b17d0* ai;  // 0x240
};

struct UnkShakernautAI_l6ae480 {
    u8 pad_0x0[0x30];
    UnkShakernautOwner_l6b17d0* owner;  // 0x30
};

// The sides near a point: up to 16.
struct UnkSides_l6b17d0 {
    UnkNavMeshHits hits;
    u8 storage[16 * sizeof(UnkNavMeshHit)];

    UnkSides_l6b17d0() { hits.count = 0; }
    ~UnkSides_l6b17d0() {
        for (u64 i = 0; i < hits.count; ++i)
            hits.items()[i].~UnkNavMeshHit();
    }
};

static inline UnkNavMeshManager* NavMeshManager() {
    UnkNavMeshManager* manager = g_unk_71726a4510;
    if (!manager) {
        manager = static_cast<UnkNavMeshManager*>(AllocateObject(sizeof(UnkNavMeshManager), 0x3f));
        fn_7100ebf278(manager);
        g_unk_71726a4510 = manager;
    }
    return manager;
}

// The sides near `point` that pass the filters.
static inline bool FindSides(UnkNavMesh* mesh, const CVector2D& point, const UnkUpFilter_l6b17d0& direction,
                             UnkNavMeshHits& out, UnkNoCallback_l6b17d0 filter, UnkNoCallback_l6b17d0 verdict) {
    return fn_710027b780(
        mesh, &point, 0, 0, 0, 0, reinterpret_cast<UnkDirectionFilter*>(const_cast<UnkUpFilter_l6b17d0*>(&direction)), &out,
        reinterpret_cast<const UnkNavMeshCallback<bool, u16, u8, void*, void*, u64, u32, u32>&>(filter),
        reinterpret_cast<const UnkNavMeshCallback<s32, UnkNavMeshSideSegment*>&>(verdict));
}

static inline const CVector2D& Vertex(UnkNavMesh* mesh, u16 index) {
    return *reinterpret_cast<const CVector2D*>(CNavMesh_GetVertex(mesh, index));
}

// Sets `segment` to the one between a side's two vertices.
static inline void SetSegment(UnkSegment2D* segment, UnkNavMeshManager* manager, UnkNavMeshSidePair ends) {
    new (segment) UnkSegment2D(Vertex(manager->navmesh, ends.a), Vertex(manager->navmesh, ends.b));
}

static inline f32 Dot(const UnkVec2Result& a, const UnkVec2f_A5& b) { return a.x * b.x + a.y * b.y; }

static inline ReflectedObject* AsAICharClass(ReflectedObject* object) {
    return object && fn_710009d50c(object->refl_GetDynamicClass(), fn_7100408b2c()) ? object : nullptr;
}

bool fn_71006b17d0(UnkShakernautAI_l6ae480* self, bool forward, const CVector2D* from, f32* distance) {
    UnkNavMeshManager* manager = NavMeshManager();
    UnkEnemyMovement_A5* movement = self->owner->movement;
    f32 from_x = from->x;
    f32 from_y = from->y;
    CVector2D point = {from_x, from_y};
    UnkVec2f_A5 up = fn_71010c9a1c(movement);
    UnkNavMesh* mesh = NavMeshManager()->navmesh;
    u16 start_cell = CNavMesh_FindCellIndexAtPoint(mesh, &point, 0);

    UnkSides_l6b17d0 sides;
    if (!FindSides(mesh, point, UnkUpFilter_l6b17d0(-1.0f), sides.hits, UnkNoCallback_l6b17d0(), UnkNoCallback_l6b17d0()))
        return false;

    u8 side = sides.hits.At(0).side;
    CVector2D position = point;
    u16 cell = start_cell;
    while (*distance > 0.0f) {
        UnkSegment2D ground;
        if (start_cell == 0xffff)
            return false;
        SetSegment(&ground, manager, fn_71002afe60(fn_710027a33c(manager->navmesh, cell), &side));
        u8 next_side;
        u16 next_cell;
        const CVector2D& far_end = forward ? ground.end : ground.start;
        f32 dx = far_end.x - position.x;
        f32 dy = far_end.y - position.y;
        f32 length = sqrtf(dx * dx + dy * dy);
        if (length >= *distance)
            break;
        *distance -= length;

        u32 flags = fn_7100413fd0(reinterpret_cast<UnkSource_7100286798*>(AsAICharClass(self->owner->ai->char_class)));
        if (fn_710027c460(manager->navmesh, cell, side, forward,
                          &static_cast<const CVector2D&>(CVector2D{100.0f, 100.0f}), flags, &next_cell, &next_side)) {
            side = next_side;
            cell = next_cell;
            UnkNavMeshSidePair next_ends = fn_71002afe60(fn_710027a33c(manager->navmesh, cell), &side);
            UnkSegment2D next(Vertex(manager->navmesh, next_ends.a), Vertex(manager->navmesh, next_ends.b));
            const CVector2D& near_end = forward ? next.start : next.end;
            position = near_end;
            if (!(Dot(fn_7100125e78(&next), up) > 0.99f))
                return false;
        }
    }
    return true;
}
