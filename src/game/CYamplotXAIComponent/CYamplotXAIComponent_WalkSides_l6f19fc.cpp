// CYamplotXAIComponent's unit: walks the navigation mesh's sides from a point, one way or the other, and spends
// `distance` on them; true when it ran out, false where the ground turns away from the movement's up.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/math/CVector.h"
#include "base/math/CVectorOps.h"
#include "base/math/UnkSegment2D.h"
#include "game/CCharClassAIComponent.h"
#include "game/UnkNavMeshCallback.h"
#include "game/UnkNavMeshCell.h"
#include "game/UnkNavMeshHits.h"
#include "game/UnkNavMeshManager.h"
#include "game/navmesh/CNavMesh.h"
#include "types.h"

using base::math::CVector2D;

struct UnkVec2f_A5 {
    f32 x, y;
    UnkVec2f_A5(f32 x_, f32 y_) : x(x_), y(y_) {}
    UnkVec2f_A5(const UnkVec2f_A5& o) : x(o.x), y(o.y) {}
};

struct UnkEnemyMovement_A5;
UnkVec2f_A5 fn_71010c9a1c(UnkEnemyMovement_A5* self);

using UnkNavSideFilter = UnkNavMeshCallback<bool, u16, u8, void*, void*, u64, u32, u32>;
using UnkNavSideVerdict = UnkNavMeshCallback<s32, UnkNavMeshSideSegment*>;

// The sides near a point: up to 16.
struct UnkSides_l6f19fc {
    UnkNavMeshHits hits;
    u8 storage[0xc0];

    UnkSides_l6f19fc() { hits.count = 0; }
    ~UnkSides_l6f19fc() { hits.Clear(); }
};

// The ways a side may face, as fn_710027b780 takes them: from straight down to straight up.
struct UnkFacing_l6f19fc {
    CVector2D from;
    CVector2D to;    // 0x8
    u32 field_0x10;
    u32 field_0x14;  // not written

    UnkFacing_l6f19fc(f32 from_x, f32 from_y, f32 to_x, f32 to_y) {
        from.x = from_x;
        from.y = from_y;
        to.x = to_x;
        to.y = to_y;
        field_0x10 = 0;
    }
};
static_assert(sizeof(UnkFacing_l6f19fc) == 0x18, "layout");

// The mesh query's callbacks as it is given them, by value.
struct UnkSideFilterArg_l6f19fc : UnkNavSideFilter {
    UnkSideFilterArg_l6f19fc() : UnkNavSideFilter{nullptr, nullptr} {}
    UnkSideFilterArg_l6f19fc(const UnkSideFilterArg_l6f19fc& other) : UnkNavSideFilter{other.ctx, other.fn} {}
};
struct UnkSideVerdictArg_l6f19fc : UnkNavSideVerdict {
    UnkSideVerdictArg_l6f19fc() : UnkNavSideVerdict{nullptr, nullptr} {}
    UnkSideVerdictArg_l6f19fc(const UnkSideVerdictArg_l6f19fc& other) : UnkNavSideVerdict{other.ctx, other.fn} {}
};

static inline bool FindSides(UnkNavMesh* mesh, const UnkVec2Result& at, UnkFacing_l6f19fc&& facing,
                             UnkSides_l6f19fc& sides, UnkSideFilterArg_l6f19fc filter,
                             UnkSideVerdictArg_l6f19fc verdict) {
    return fn_710027b780(mesh, reinterpret_cast<const CVector2D*>(&at), 0, 0, 0, 0,
                         reinterpret_cast<UnkDirectionFilter*>(&facing), &sides.hits, filter, verdict);
}

struct UnkYamplotOwner_l6f19fc {
    u8 pad_0x0[0x218];
    UnkEnemyMovement_A5* movement;  // 0x218
};

struct UnkYamplotXAI_l6f19fc {
    u8 pad_0x0[0x30];
    UnkYamplotOwner_l6f19fc* owner;  // 0x30
    u8 pad_0x38[0x14728 - 0x38];
    UnkSource_7100286798* source;  // 0x14728
};
static_assert(__builtin_offsetof(UnkYamplotXAI_l6f19fc, source) == 0x14728, "layout");

static inline UnkNavMeshManager* NavMeshManager() {
    UnkNavMeshManager* manager = g_unk_71726a4510;
    if (!manager) {
        manager = static_cast<UnkNavMeshManager*>(AllocateObject(sizeof(UnkNavMeshManager), 0x3f));
        fn_7100ebf278(manager);
        g_unk_71726a4510 = manager;
    }
    return manager;
}

static inline const CVector2D& Vertex(UnkNavMesh* mesh, u16 index) {
    return *reinterpret_cast<const CVector2D*>(CNavMesh_GetVertex(mesh, index));
}

static inline f32 Dot(UnkVec2Result a, const UnkVec2f_A5& b) { return a.x * b.x + a.y * b.y; }

bool fn_71006f19fc(UnkYamplotXAI_l6f19fc* self, u32 direction, UnkVec2Result place, f32* distance) {
    UnkNavMeshManager* manager = NavMeshManager();
    UnkEnemyMovement_A5* movement = self->owner->movement;
    UnkVec2Result start(place.x, place.y);
    UnkVec2f_A5 up = fn_71010c9a1c(movement);
    UnkNavMesh* mesh = NavMeshManager()->navmesh;
    u16 cell = CNavMesh_FindCellIndexAtPoint(mesh, reinterpret_cast<const CVector2D*>(&start), 0);
    UnkSides_l6f19fc sides;
    if (!FindSides(mesh, start, UnkFacing_l6f19fc(0.0f, -1.0f, 0.0f, 1.0f), sides,
                   UnkSideFilterArg_l6f19fc(), UnkSideVerdictArg_l6f19fc()))
        return false;
    u8 side = sides.hits.At(0).side;
    CVector2D at = {start.x, start.y};
    while (*distance > 0.0f) {
        UnkNavMeshSidePair ends = fn_71002afe60(fn_710027a33c(manager->navmesh, cell), &side);
        UnkSegment2D edge(Vertex(manager->navmesh, ends.a), Vertex(manager->navmesh, ends.b));
        const CVector2D& corner = direction == 0 ? edge.start : edge.end;
        f32 length = base::math::Length(CVector2D{corner.x - at.x, corner.y - at.y});
        if (length >= *distance)
            break;
        *distance -= length;

        u32 flags = fn_7100413fd0(self->source);
        u8 next_side;
        u16 next_cell;
        if (!fn_710027c460(manager->navmesh, cell, side, direction == 1,
                           &static_cast<const CVector2D&>(CVector2D{100.0f, 100.0f}), flags, &next_cell,
                           &next_side))
            continue;
        side = next_side;
        cell = next_cell;
        UnkNavMeshSidePair next_ends = fn_71002afe60(fn_710027a33c(manager->navmesh, cell), &side);
        UnkSegment2D next(Vertex(manager->navmesh, next_ends.a), Vertex(manager->navmesh, next_ends.b));
        const CVector2D& near_corner = direction == 1 ? next.start : next.end;
        at.x = near_corner.x;
        at.y = near_corner.y;
        if (!(Dot(fn_7100125e78(&next), up) > 0.99f))
            return false;
    }
    return true;
}
