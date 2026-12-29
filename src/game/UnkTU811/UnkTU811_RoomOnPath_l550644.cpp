// UnkTU811 (CEmmyAIComponent's unit): adds to a distance how far the E.M.M.I. can go straight on: the length of
// the navigation mesh's sides in line with the one its path stands on, ahead and behind, up to a goal that lies
// straight ahead. False when it doesn't walk on a valid cell.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/global/CRntVector.h"
#include "base/math/CVector.h"
#include "base/math/CVectorOps.h"
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "game/CEnemyMovement.h"
#include "game/UnkNavMeshCell.h"
#include "game/UnkNavMeshHit.h"
#include "game/UnkNavMeshManager.h"
#include "game/UnkPath442.h"
#include "game/UnkTU363.h"
#include "game/navmesh/CNavMesh.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;
using base::math::Vector3;

struct UnkGoalRecord_l550644 {
    u8 pad_0x0[0x10];
    s32 kind;  // 0x10

    // The original reads it again for each test.
    s32 Kind() const { return __atomic_load_n(&kind, __ATOMIC_RELAXED); }
};

struct UnkGoalHead_l550644 {
    u8 pad_0x0[0x10];
    UnkGoalRecord_l550644* record;  // 0x10
};

struct UnkGoal1_l550644 {
    u8 pad_0x0[0x3810c];
    Vector3 position;  // 0x3810c
};

struct UnkGoal7_l550644 {
    u8 pad_0x0[0x3811c];
    Vector3 position;  // 0x3811c
};

// The goals by kind and, first, the current one.
struct UnkGoals_l550644 {
    UnkGoalHead_l550644* head;
    UnkGoal1_l550644* kind1;  // 0x8
    u8 pad_0x10[0x28];
    UnkGoal7_l550644* kind7;  // 0x38
};

struct UnkNavigation_l550644 {
    u8 pad_0x0[0xb0];
    UnkGoals_l550644* goals;  // 0xb0
};

struct UnkMovement_l550644 {
    u8 pad_0x0[0x974];
    CVector2D position;  // 0x974
    u8 pad_0x97c[0x8];
    u32 segment;  // 0x984
};

struct UnkTracked_l550644 {
    void** vtable;

    UnkNavMeshCell* GetCell() {
        return reinterpret_cast<UnkNavMeshCell* (*)(UnkTracked_l550644*)>(vtable[0x2d0 / 8])(this);
    }
};

struct UnkOwner_l550644 {
    u8 pad_0x0[0x38];
    base::math::Matrix44 transform;  // 0x38
    u8 pad_0x78[0x1f8 - 0x78];
    UnkTracked_l550644* tracked;  // 0x1f8
    u8 pad_0x200[0x18];
    UnkMovement_l550644* movement;  // 0x218
    u8 pad_0x220[0x78];
    UnkNavigation_l550644* navigation;  // 0x298
};

struct UnkEmmyAI_l550644 {
    u8 pad_0x0[0x30];
    UnkOwner_l550644* owner;  // 0x30
    u8 pad_0x38[0x30];
    UnkPath442 path;  // 0x68
};

// A side's edge: its length and direction.
struct UnkEdge_l550644 {
    u8 pad_0x0[0x8];
    f32 length;           // 0x8
    CVector2D direction;  // 0xc
};

struct UnkMeshCell_l550644 {
    u8 data[0x70];

    UnkNavMeshCell* Get() { return reinterpret_cast<UnkNavMeshCell*>(this); }
    const UnkEdge_l550644* Edge(const u8& side) {
        return reinterpret_cast<const UnkEdge_l550644*>(fn_71002afbe4(Get(), &side));
    }
};

struct UnkMesh_l550644 {
    u8 pad_0x0[0x290];
    UnkMeshCell_l550644* cells;  // 0x290

    UnkNavMesh* Get() { return reinterpret_cast<UnkNavMesh*>(this); }
    UnkMeshCell_l550644* Cell(u16 id) { return &cells[id]; }
};

// Where a walk along the sides ends, and how long it is.
struct UnkWalk_l550644 {
    u16 cell;
    u8 side;
    CVector2D point;  // 0x4
    f32 length;       // 0xc

    UnkWalk_l550644() { fn_71002878dc(reinterpret_cast<UnkMsg_b152*>(this)); }
    ~UnkWalk_l550644() { fn_7100287954(reinterpret_cast<UnkMsg_b152*>(this)); }

    void SetPoint(const CVector2D& p) {
        point.x = p.x;
        point.y = p.y;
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

// Walks the sides from the point at `t` of the side `from`, for as long as `step` takes each side.
template <class Step>
static inline UnkWalk_l550644 WalkSides(UnkMesh_l550644* mesh, const UnkNavMeshHit& from, f32 t, bool forward,
                                        const CVector2D& widths, Step step) {
    UnkWalk_l550644 walk;
    if (from.IsValid()) {
        UnkMeshCell_l550644* cell = mesh->Cell(from.cell);
        const UnkEdge_l550644* edge = cell->Edge(from.side);
        UnkNavMeshSideSegment segment;
        segment = {{0.0f, 0.0f}, {0.0f, 0.0f}, -1.0f};
        fn_71002afea8(cell->Get(), &from.side, &segment);
        walk.cell = from.cell;
        walk.length = 0.0f;
        walk.side = from.side;
        const CVector2D across = segment.end - segment.start;
        walk.SetPoint(segment.start + CVector2D{t * across.x, t * across.y});
        if (step(edge)) {
            walk.length = (forward ? 1.0f - t : t) * edge->length;
            walk.SetPoint(forward ? segment.end : segment.start);
            UnkNavMeshSideSegment next_segment;
            const CVector2D& next_point = forward ? next_segment.end : next_segment.start;
            for (;;) {
                u16 next_cell = 0xffff;
                u8 next_side = 0xff;
                if (!fn_710027c460(mesh->Get(), walk.cell, walk.side, forward, &widths, 0, &next_cell, &next_side))
                    break;
                UnkMeshCell_l550644* next = mesh->Cell(next_cell);
                const UnkEdge_l550644* next_edge = next->Edge(next_side);
                if (!step(next_edge))
                    break;
                next_segment = {{0.0f, 0.0f}, {0.0f, 0.0f}, -1.0f};
                fn_71002afea8(next->Get(), &next_side, &next_segment);
                walk.length = next_edge->length + walk.length;
                walk.SetPoint(next_point);
                walk.cell = next_cell;
                walk.side = next_side;
            }
        }
    }
    return walk;
}

// The distance to a goal when it lies straight ahead, else -1.
inline f32 DistanceTo(Vector3 position, const UnkMovement_l550644* movement, const CVector2D& facing) {
    CVector2D goal;
    fn_710007b430(&goal, &reinterpret_cast<const CVector3D&>(position));
    CVector2D direction = goal - movement->position;
    Normalize(direction);
    if (Dot(direction, facing) > 0.99f)
        return Length(goal - movement->position);
    return -1.0f;
}

// The distance to the current goal when it lies straight ahead, else -1.
static inline f32 DistanceToGoal(const UnkGoals_l550644* goals, const UnkMovement_l550644* movement,
                                 const CVector2D& facing) {
    if (!goals->head || !goals->head->record)
        return -1.0f;
    if (goals->head->record->Kind() == 1 && goals->kind1)
        return DistanceTo(goals->kind1->position, movement, facing);
    if (goals->head->record->Kind() == 7 && goals->kind7)
        return DistanceTo(goals->kind7->position, movement, facing);
    return -1.0f;
}

bool fn_7100550644(UnkEmmyAI_l550644* self, f32* distance, bool) {
    *distance = 200.0f;
    UnkMovement_l550644* movement = self->owner->movement;
    if (!movement || fn_71010cc3a4(movement) != 1)
        return false;
    if (!self->owner->tracked->GetCell() || !fn_71002b005c(self->owner->tracked->GetCell()))
        return false;

    CVector2D facing;
    {
        const base::math::Matrix44& m = fn_710002614c(&self->owner->transform);
        const Vector3 axis(m.m[2], m.m[6], m.m[10]);
        fn_710007b430(&facing, &reinterpret_cast<const CVector3D&>(axis));
    }
    const f32 to_goal = DistanceToGoal(self->owner->navigation->goals, movement, facing);

    const u32 segment = movement->segment;
    if (segment >= self->path.SegmentCount())
        return true;
    const u32* entry = GetPathSegmentEntryOrFallback(&self->path, segment);
    if (*reinterpret_cast<const s16*>(entry) == -1)
        return true;

    f32 ahead;
    f32 behind;
    {
        UnkNavMeshHit hit(entry, &movement->position);
        UnkMesh_l550644* mesh = reinterpret_cast<UnkMesh_l550644*>(NavMeshManager()->navmesh);
        UnkMeshCell_l550644* cell =
            reinterpret_cast<UnkMeshCell_l550644*>(fn_710027a328(mesh->Get(), *reinterpret_cast<const u16*>(entry)));
        UnkNavMeshSideSegment side;
        side = {{0.0f, 0.0f}, {0.0f, 0.0f}, -1.0f};
        fn_71002afea8(cell->Get(), &hit.side, &side);
        const UnkEdge_l550644* edge = cell->Edge(hit.side);
        const f32 t = Dot(hit.point - side.start, edge->direction) / edge->length;
        const bool forward = Dot(edge->direction, facing) > 0.0f;
        UnkWalk_l550644 walk_ahead =
            WalkSides(mesh, hit, t, forward, CVector2D{42.0f, 42.0f}, [edge](const UnkEdge_l550644* next) {
                return Dot(next->direction, edge->direction) > 0.99f;
            });
        ahead = walk_ahead.length;
        UnkWalk_l550644 walk_behind =
            WalkSides(mesh, hit, t, !forward, CVector2D{42.0f, 42.0f}, [edge](const UnkEdge_l550644* next) {
                return Dot(next->direction, edge->direction) > 0.99f;
            });
        behind = walk_behind.length;
    }
    behind -= 150.0f;
    if (behind >= 0.0f) {
        ahead -= 50.0f;
        if (ahead >= 0.0f) {
            f32 room = ahead < behind ? ahead : behind;
            if (to_goal >= 0.0f)
                room = room < to_goal ? room : to_goal;
            *distance = fminf(room, 200.0f) + *distance;
        }
    }
    return true;
}
