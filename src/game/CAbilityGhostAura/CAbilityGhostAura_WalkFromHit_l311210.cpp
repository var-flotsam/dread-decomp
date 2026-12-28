// CAbilityGhostAura unit: probes the navigation mesh along a sweep and walks the sides of the cells from what it
// hits, one way for the first walk and the other way for the second, for as long as the sweep leaves distance.
// Returns how far along the sweep the hit is.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/UnkNoArg.h"
#include "base/global/CRntVector.h"
#include "base/math/CVectorOps.h"
#include "base/math/UnkSegment2D.h"
#include "base/math/Vector3.h"
#include "game/UnkNavMeshCell.h"
#include "game/UnkNavMeshHit.h"
#include "game/UnkNavMeshManager.h"
#include "game/UnkSweep2D.h"
#include "game/UnkTU362.h"
#include "game/UnkTU363.h"
#include "game/UnkTU55.h"
#include "game/malloc.h"
#include "game/navmesh/CNavMesh.h"
#include "types.h"

using base::global::CRntVector;
using base::math::CVector2D;
using base::math::CVector3D;

struct UnkNavMeshPoint_b0252;
f32 fn_7100287748(UnkNavMeshPoint_b0252* self, UnkNavMesh* mesh);

// The walk so far: its length, the points reached and the normals of the sides crossed.
struct UnkGhostAuraWalk_l31526c {
    f32 length;
    CRntVector<UnkVec2Result> points;
    CRntVector<UnkVec2Result> normals;
};
static_assert(__builtin_offsetof(UnkGhostAuraWalk_l31526c, normals) == 0x30, "layout");

// The callback's captures, all by reference.
struct UnkGhostAuraWalkStep_l31526c {
    UnkGhostAuraWalk_l31526c** walk;
    UnkVec2Result* position;
    f32* remaining;
    u8* forward;  // 0: the walk goes to the sides' start points; otherwise to their end points
    f32* max_distance;
};
bool fn_710031526c(UnkGhostAuraWalkStep_l31526c* self, const UnkNavMeshCell* cell, const u8* side);

// The walk so far: its length, the points reached and the normals of the sides crossed.
struct UnkSideWalk_l315658 {
    f32 length;
    u8 pad_0x4[0x4];
    CRntVector<UnkVec2Result> points;   // 0x8
    CRntVector<UnkVec2Result> normals;  // 0x30
};

// The callback's captures, all by reference.
struct UnkSideWalkStep_l315658 {
    UnkSideWalk_l315658** walk;
    f32* remaining;
    UnkVec2Result* position;
    u8* reversed;  // not 0: the walk goes from the sides' end points to their start points
    f32* max_distance;
};
bool fn_7100315658(UnkSideWalkStep_l315658* self, const UnkNavMeshCell* cell, const u8* side);

static inline bool TakeStep(UnkGhostAuraWalkStep_l31526c& step, const UnkNavMeshCell* cell, const u8* side) {
    return fn_710031526c(&step, cell, side);
}
static inline bool TakeStep(UnkSideWalkStep_l315658& step, const UnkNavMeshCell* cell, const u8* side) {
    return fn_7100315658(&step, cell, side);
}

// The probe's result: no cell (0xffff), no side (0xff), the rest cleared.
struct UnkGhostAuraProbe_l311210 {
    u16 cell = 0xffff;
    u8 side = 0xff;
    CVector3D pos = {0.0f, 0.0f, 0.0f};  // 0x4
    CVector3D field_0x10 = {0.0f, 0.0f, 0.0f};
    CVector3D normal = {0.0f, 0.0f, 0.0f};  // 0x1c
    f32 fraction = 0.0f;                    // 0x28
    f32 field_0x2c = 0.0f;
};
static_assert(sizeof(UnkGhostAuraProbe_l311210) == 0x30, "layout");

// A point of the mesh plane, from one in space.
struct UnkGhostAuraFlat_l311210 {
    f32 x;
    f32 y;

    explicit UnkGhostAuraFlat_l311210(const CVector3D& v) { fn_710007b430(reinterpret_cast<CVector2D*>(this), &v); }
    operator const UnkVec2Result&() const { return reinterpret_cast<const UnkVec2Result&>(*this); }
};

// Where a walk along the sides ends.
struct UnkGhostAuraWalkEnd_l311210 {
    u16 cell;
    u8 side;
    CVector2D point;  // 0x4
    f32 distance;     // 0xc

    UnkGhostAuraWalkEnd_l311210() { fn_71002878dc(reinterpret_cast<UnkMsg_b152*>(this)); }
    ~UnkGhostAuraWalkEnd_l311210() { fn_7100287954(reinterpret_cast<UnkMsg_b152*>(this)); }

    void MoveTo(const UnkVec2Result& to) {
        const UnkVec2Result p = to;
        point.x = p.x;
        point.y = p.y;
    }
};

// A side's record: its index, length and direction.
struct UnkWalkEdge_l311210 {
    u8 index;
    u8 pad_0x1[7];
    f32 length;           // 0x8
    CVector2D direction;  // 0xc
};

struct UnkWalkCell_l311210 {
    UnkNavMeshCell cell;
    u8 pad_0x68[8];
};

struct UnkWalkMesh_l311210 {
    u8 pad_0x0[0x290];
    UnkWalkCell_l311210* cells;  // 0x290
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

static inline UnkNavMeshCell* CellAt(UnkNavMesh* mesh, u16 cell) {
    return &reinterpret_cast<UnkWalkMesh_l311210*>(mesh)->cells[cell].cell;
}

static inline UnkWalkEdge_l311210* EdgeAt(UnkNavMeshCell* cell, const u8* side) {
    return reinterpret_cast<UnkWalkEdge_l311210*>(fn_71002afbe4(cell, side));
}

// The point of the side that a walk reaches last.
static inline const UnkVec2Result& FarPoint(const UnkNavMeshSideSegment& segment, bool forward) {
    return reinterpret_cast<const UnkVec2Result&>(forward ? segment.end : segment.start);
}

// Walks the sides from a point `along` the side of `from`, telling `step` each side, until it stops the walk, the
// sides end or the walk is `limit` long (0 for no limit).
template <class Step>
static inline UnkGhostAuraWalkEnd_l311210 WalkSides(UnkNavMesh* mesh, const UnkNavMeshHit& from, f32 along, f32 limit,
                                                    bool forward, const CVector2D& widths, u32 flags, Step step) {
    UnkGhostAuraWalkEnd_l311210 end;
    if (!from.IsValid())
        return end;
    UnkNavMeshCell* cell = CellAt(mesh, from.cell);
    UnkWalkEdge_l311210* edge = EdgeAt(cell, &from.side);
    UnkNavMeshSideSegment segment = {};
    segment.field_0x10 = -1.0f;
    fn_71002afea8(cell, &from.side, &segment);
    const CVector2D way = segment.end - segment.start;
    const CVector2D offset = {along * way.x, along * way.y};
    end.distance = 0.0f;
    end.cell = from.cell;
    end.side = from.side;
    end.point = segment.start + offset;
    if (!TakeStep(step, cell, &edge->index))
        return end;

    f32 rest = (forward ? 1.0f - along : along) * edge->length;
    if (!(limit <= 0.0f || rest < limit)) {
        end.distance = limit;
        const CVector2D delta = {limit * edge->direction.x, limit * edge->direction.y};
        end.point = forward ? end.point + delta : end.point - delta;
        return end;
    }
    end.MoveTo(FarPoint(segment, forward));
    end.distance = rest;
    u16 at_cell = from.cell;
    u8 at_side = from.side;
    for (;;) {
        u16 next_cell = 0xffff;
        u8 next_side = 0xff;
        UnkNavMeshSideSegment next;
        if (!fn_710027c460(mesh, at_cell, at_side, forward, &widths, flags, &next_cell, &next_side))
            break;
        const CVector2D& corner = forward ? next.end : next.start;
        cell = CellAt(mesh, next_cell);
        edge = EdgeAt(cell, &next_side);
        if (!TakeStep(step, cell, &edge->index))
            break;
        next = UnkNavMeshSideSegment{};
        next.field_0x10 = -1.0f;
        fn_71002afea8(cell, &next_side, &next);
        if (!(limit <= 0.0f || end.distance + edge->length < limit)) {
            f32 left = limit - end.distance;
            end.distance = limit;
            const CVector2D delta = {left * edge->direction.x, left * edge->direction.y};
            end.point = forward ? next.start + delta : next.end - delta;
            end.cell = next_cell;
            end.side = next_side;
            break;
        }
        end.distance = edge->length + end.distance;
        end.point.x = corner.x;
        end.point.y = corner.y;
        at_side = next_side;
        at_cell = next_cell;
        end.cell = at_cell;
        end.side = at_side;
    }
    return end;
}

static inline f32 AtLeastZero(f32 v) {
    return !(v < 0.0f) ? v : 0.0f;
}

f32 fn_7100311210(UnkNoArg self, const UnkSweep2D* sweep, f32 range, f32 half_width, f32 max_distance,
                  UnkGhostAuraWalk_l31526c* walk, UnkSideWalk_l315658* back_walk) {
    UnkNavMesh* mesh = NavMeshManager()->navmesh;
    if (!mesh)
        return 1.7446744e19f;
    UnkGhostAuraProbe_l311210 probe;
    if (!fn_7100ebfa7c(NavMeshManager(), sweep, reinterpret_cast<Result*>(&probe), 0.0f, 0, -1.0f))
        return 3.40282347e+38f;

    const f32 fraction = probe.fraction;
    const UnkVec2Result direction = fn_7100125a64(sweep);
    const bool is_forward = direction.x > 0.0f;
    u8 forward = is_forward;
    if (walk) {
        f32 remaining = AtLeastZero(1.0f - fraction) * range;
        walk->points.PushBackCopy(UnkGhostAuraFlat_l311210(probe.pos));
        walk->normals.PushBackCopy(UnkGhostAuraFlat_l311210(probe.normal));
        UnkGhostAuraFlat_l311210 position(probe.pos);
        UnkNavMeshHit hit;
        hit.cell = probe.cell;
        hit.side = probe.side;
        fn_710007b444(&hit.point, reinterpret_cast<const UnkVec3*>(&probe.pos));
        f32 along = fn_7100287748(reinterpret_cast<UnkNavMeshPoint_b0252*>(&hit), mesh);
        UnkGhostAuraWalkEnd_l311210 end = WalkSides(mesh, hit, along, range + half_width, is_forward, CVector2D{half_width * 2.0f, half_width * 2.0f}, 0,
                  UnkGhostAuraWalkStep_l31526c{&walk, reinterpret_cast<UnkVec2Result*>(&position), &remaining, &forward,
                                               &max_distance});
    }
    if (back_walk) {
        const bool is_backward = !is_forward;
        f32 remaining = AtLeastZero(1.0f - fraction) * range;
        UnkGhostAuraFlat_l311210 position(probe.pos);
        back_walk->points.PushBackCopy(position);
        back_walk->normals.PushBackCopy(UnkGhostAuraFlat_l311210(probe.normal));
        UnkNavMeshHit hit;
        hit.cell = probe.cell;
        hit.side = probe.side;
        fn_710007b444(&hit.point, reinterpret_cast<const UnkVec3*>(&probe.pos));
        f32 along = fn_7100287748(reinterpret_cast<UnkNavMeshPoint_b0252*>(&hit), mesh);
        UnkGhostAuraWalkEnd_l311210 end = WalkSides(mesh, hit, along, range + half_width, is_backward, CVector2D{half_width * 2.0f, half_width * 2.0f}, 0,
                  UnkSideWalkStep_l315658{&back_walk, &remaining, reinterpret_cast<UnkVec2Result*>(&position), &forward,
                                          &max_distance});
    }
    return fraction;
}
