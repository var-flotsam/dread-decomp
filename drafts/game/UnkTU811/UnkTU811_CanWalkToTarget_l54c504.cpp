// UnkTU811 (CEmmyAIComponent's unit): whether the E.M.M.I. can walk straight along the floor to below its target:
// finds the side of the navigation mesh it stands on (at the end of its smart link or on its path), and walks the
// sides in line with it towards the target.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/UnkEmptyDtorElem.h"
#include "base/global/CRntVector.h"
#include "base/math/CVector.h"
#include "base/math/CVectorOps.h"
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "base/reflection/CClass.h"
#include "game/CEnemyMovement.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkNavMeshCell.h"
#include "game/UnkNavMeshHit.h"
#include "game/UnkNavMeshManager.h"
#include "game/UnkObject_0x100.h"
#include "game/UnkPath442.h"
#include "game/UnkTU361.h"
#include "game/UnkTU363.h"
#include "game/UnkTU376.h"
#include "game/UnkTU54.h"
#include "game/UnkTU55.h"
#include "game/navmesh/CNavMesh.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;
using base::math::Matrix44;
using base::math::Vector3;

// CCharClassEmmyAllowCheckTargetReachableInSmartLinkTrack::refl_GetClass.
const base::reflection::CClass* fn_7100c15438();

struct UnkEmmyAI_b57a3;

// A side of a cell.
struct UnkCellSide_l54c504 {
    u16 cell;
    u8 side;
    u32 pad_0x4;

    UnkCellSide_l54c504() { fn_71002874bc(this); }
    ~UnkCellSide_l54c504() { fn_71002874dc(this); }
};

// A smart link: its cells and where it ends.
struct UnkLink_l54c504 {
    u8 pad_0x0[0x2];
    s16 from;  // 0x2
    u8 pad_0x4[0x1e - 0x4];
    s16 to;           // 0x1e
    CVector2D point;  // 0x20
    CVector3D angles;  // 0x28
    u8 pad_0x34[0x100 - 0x34];

    UnkLink_l54c504() { fn_71002b57bc(Object()); }
    ~UnkLink_l54c504() { fn_71002b6094(Object()); }
    UnkLink_l54c504& operator=(const UnkLink_l54c504& other) {
        fn_71002b5c90(Object(), reinterpret_cast<const UnkObject_0x100*>(&other));
        return *this;
    }
    UnkObject_0x100* Object() { return reinterpret_cast<UnkObject_0x100*>(this); }
};
static_assert(sizeof(UnkLink_l54c504) == 0x100, "layout");

struct UnkMovement_l54c504 {
    void** vtable;
    u8 pad_0x8[0x974 - 0x8];
    CVector2D position;  // 0x974
    u8 pad_0x97c[0x8];
    u32 segment;  // 0x984
    u8 pad_0x988[0x1870 - 0x988];
    UnkLink_l54c504 link;  // 0x1870
    bool has_link;         // 0x1970

    Vector3 Up() { return reinterpret_cast<Vector3 (*)(UnkMovement_l54c504*)>(vtable[0x280 / 8])(this); }
};
static_assert(__builtin_offsetof(UnkMovement_l54c504, has_link) == 0x1970, "layout");

struct UnkOwner_l54c504 {
    u8 pad_0x0[0x44];
    f32 x;  // 0x44
    u8 pad_0x48[0x218 - 0x48];
    UnkMovement_l54c504* movement;     // 0x218
    UnkAnimationComponent* animation;  // 0x220
};

struct UnkEmmyAI_l54c504 {
    void** vtable;
    u8 pad_0x8[0x30 - 0x8];
    UnkOwner_l54c504* owner;  // 0x30
    u8 pad_0x38[0x30];
    UnkPath442 path;  // 0x68
    u8 pad_0xe0[0x14b5a - 0xe0];
    bool has_target;  // 0x14b5a
    u8 pad_0x14b5b[0x14ba8 - 0x14b5b];
    CVector3D target;  // 0x14ba8

    bool vf_0x868() { return reinterpret_cast<bool (*)(UnkEmmyAI_l54c504*)>(vtable[0x868 / 8])(this); }
};
static_assert(__builtin_offsetof(UnkEmmyAI_l54c504, path) == 0x68, "layout");
static_assert(__builtin_offsetof(UnkEmmyAI_l54c504, target) == 0x14ba8, "layout");

// The way fn_7100ebfa7c probes: from a point to another.
struct UnkSweep_l54c504 {
    CVector2D start;
    CVector2D end;
    CVector2D delta;

    UnkSweep_l54c504(const CVector2D& s, const CVector2D& e) {
        start.x = s.x;
        start.y = s.y;
        end.x = e.x;
        end.y = e.y;
        delta.x = end.x - start.x;
        delta.y = end.y - start.y;
    }
};

// What it finds: the side, the point on it and the side's normal.
struct UnkSweepResult_l54c504 {
    u16 cell;
    u8 side;
    f32 values[11];  // 0x4

    UnkSweepResult_l54c504() : cell(0xffff), side(0xff) {
        for (f32& value : values)
            value = 0.0f;
    }
    const UnkVec3* Point() const { return reinterpret_cast<const UnkVec3*>(values); }
    f32 NormalY() const { return values[7]; }  // 0x20
};
static_assert(sizeof(UnkSweepResult_l54c504) == 0x30, "layout");

// A side's edge: its length and direction.
struct UnkEdge_l54c504 {
    u8 pad_0x0[0x8];
    f32 length;           // 0x8
    CVector2D direction;  // 0xc
};

struct UnkMeshCell_l54c504 {
    u8 data[0x70];

    UnkNavMeshCell* Get() { return reinterpret_cast<UnkNavMeshCell*>(this); }
    const UnkEdge_l54c504* Edge(const u8& side) {
        return reinterpret_cast<const UnkEdge_l54c504*>(fn_71002afbe4(Get(), &side));
    }
};

struct UnkMesh_l54c504 {
    u8 pad_0x0[0x290];
    UnkMeshCell_l54c504* cells;  // 0x290

    UnkNavMesh* Get() { return reinterpret_cast<UnkNavMesh*>(this); }
    UnkMeshCell_l54c504* Cell(u16 id) { return &cells[id]; }
};

// Where a walk along the sides ends, and how long it is.
struct UnkWalk_l54c504 {
    u16 cell;
    u8 side;
    CVector2D point;  // 0x4
    f32 length;       // 0xc

    UnkWalk_l54c504() { fn_71002878dc(reinterpret_cast<UnkMsg_b152*>(this)); }
    ~UnkWalk_l54c504() { fn_7100287954(reinterpret_cast<UnkMsg_b152*>(this)); }

    void SetPoint(const CVector2D& p) {
        point.x = p.x;
        point.y = p.y;
    }
};

inline CVector2D operator*(f32 s, const CVector2D& v) {
    return CVector2D{s * v.x, s * v.y};
}

inline CVector2D operator-(const CVector2D& v) {
    return CVector2D{-v.x, -v.y};
}

inline bool IsNear(f32 a, f32 b, f32 tolerance) {
    return a - tolerance <= b && a + tolerance >= b;
}

static inline UnkNavMeshManager* NavMeshManager() {
    UnkNavMeshManager* manager = g_unk_71726a4510;
    if (!manager) {
        manager = static_cast<UnkNavMeshManager*>(AllocateObject(sizeof(UnkNavMeshManager), 0x3f));
        fn_7100ebf278(manager);
        g_unk_71726a4510 = manager;
    }
    return manager;
}

inline void SetIdentity(Matrix44* m) {
    m->m[0] = m->m[5] = m->m[10] = m->m[15] = 1.0f;
    m->m[1] = m->m[2] = m->m[3] = 0.0f;
    m->m[4] = m->m[6] = m->m[7] = 0.0f;
    m->m[8] = m->m[9] = m->m[11] = 0.0f;
    m->m[12] = m->m[13] = m->m[14] = 0.0f;
}

// Turns `m` by three angles.
inline void Rotate(Matrix44* m, f32 x, f32 y, f32 z) {
    base::math::CopyMatrix(m, fn_71000127c8(fn_7100078e54(x, y, z), *m));
}

inline void SetRotation(Matrix44* m, const CVector3D& angles) {
    SetIdentity(m);
    Rotate(m, angles.x, angles.y, angles.z);
}

// Walks from the point at `t` of the side `from` over the walkable sides in line with `direction`, up to the length
// `limit` when there is one.
static inline UnkWalk_l54c504 WalkStraight(UnkMesh_l54c504* mesh, const UnkNavMeshHit& from, f32 t, bool forward,
                                           const UnkEdge_l54c504* direction, f32 limit, const CVector2D& widths) {
    UnkWalk_l54c504 walk;
    if (!from.IsValid())
        return walk;
    UnkMeshCell_l54c504* cell = mesh->Cell(from.cell);
    const UnkEdge_l54c504* edge = cell->Edge(from.side);
    UnkNavMeshSideSegment segment;
    segment = {{0.0f, 0.0f}, {0.0f, 0.0f}, -1.0f};
    fn_71002afea8(cell->Get(), &from.side, &segment);
    walk.cell = from.cell;
    walk.side = from.side;
    walk.SetPoint(segment.start + t * (segment.end - segment.start));
    walk.length = 0.0f;
    if (fn_71002b005c(cell->Get()) || !(Dot(edge->direction, direction->direction) > 0.99f))
        return walk;
    const f32 length = (forward ? 1.0f - t : t) * edge->length;
    if (!(length < limit) && limit != 0.0f) {
        walk.length = limit;
        const CVector2D step = limit * edge->direction;
        walk.SetPoint(forward ? step + walk.point : walk.point - step);
        return walk;
    }
    walk.length = length;
    walk.SetPoint(forward ? segment.end : segment.start);
    UnkNavMeshSideSegment next_segment;
    const CVector2D& next_point = forward ? next_segment.end : next_segment.start;
    u16 next_cell = 0xffff;
    u8 next_side = 0xff;
    bool more = fn_710027c460(mesh->Get(), from.cell, from.side, forward, &widths, 0, &next_cell, &next_side);
    while (more) {
        UnkMeshCell_l54c504* next = mesh->Cell(next_cell);
        const UnkEdge_l54c504* next_edge = next->Edge(next_side);
        if (fn_71002b005c(next->Get()) || !(Dot(next_edge->direction, direction->direction) > 0.99f))
            break;
        next_segment = {{0.0f, 0.0f}, {0.0f, 0.0f}, -1.0f};
        fn_71002afea8(next->Get(), &next_side, &next_segment);
        if (limit != 0.0f && !(walk.length + next_edge->length < limit)) {
            const f32 rest = limit - walk.length;
            walk.length = limit;
            const CVector2D step = rest * next_edge->direction;
            walk.SetPoint(forward ? step + next_segment.start : next_segment.end - step);
            walk.cell = next_cell;
            walk.side = next_side;
            break;
        }
        walk.length = next_edge->length + walk.length;
        walk.cell = next_cell;
        walk.SetPoint(next_point);
        walk.side = next_side;
        next_cell = 0xffff;
        next_side = 0xff;
        more = fn_710027c460(mesh->Get(), walk.cell, walk.side, forward, &widths, 0, &next_cell, &next_side);
    }
    return walk;
}

static inline bool CanWalkToTarget(UnkEmmyAI_l54c504* self, bool any_link) {
    if (!self->has_target)
        return false;
    UnkMovement_l54c504* movement = self->owner->movement;
    CVector2D point = {0.0f, 0.0f};
    UnkCellSide_l54c504 at;
    bool found = false;
    if ((any_link || fn_710117b348(self->owner->animation, fn_7100c15438())) && fn_71010cc3a4(movement) == 4) {
        // At the end of its smart link, when the side there is level.
        UnkLink_l54c504 link;
        if (movement->has_link)
            link = movement->link;
        if (movement->has_link && link.from != -1 && link.to != -1) {
            const CVector2D end = link.point;
            Matrix44 frame;
            SetRotation(&frame, link.angles);
            const CVector2D up = {frame.m[1], frame.m[5]};
            const UnkSweep_l54c504 sweep(end, end - up * 90.0f);
            UnkSweepResult_l54c504 result;
            if (fn_7100ebfa7c(NavMeshManager(), reinterpret_cast<const UnkSweep2D*>(&sweep),
                              reinterpret_cast<Result*>(&result), 90.0f, 0, -1.0f)) {
                found = result.NormalY() >= 0.99f;
                fn_710007b444(&point, result.Point());
                at.cell = result.cell;
                at.side = result.side;
            }
        }
    }
    if (!found) {
        if (fn_71010cc3a4(movement) != 1)
            return false;
        if (!(movement->Up().y >= 0.99f))
            return false;
        point.x = movement->position.x;
        point.y = movement->position.y;
        CVector2D target;
        fn_710007b430(&target, &self->target);
        if (!IsNear(target.y - point.y, 0.0f, 10.0f))
            return false;
        const u32 segment = movement->segment;
        if (segment >= self->path.SegmentCount())
            return false;
        const UnkCellSide_l54c504* entry =
            reinterpret_cast<const UnkCellSide_l54c504*>(GetPathSegmentEntryOrFallback(&self->path, segment));
        const u8 side = entry->side;
        const u16 cell = entry->cell;
        at.cell = cell;
        at.side = side;
    }

    CVector2D target;
    fn_710007b430(&target, &self->target);
    if (!IsNear(target.y - point.y, 0.0f, 10.0f))
        return false;
    if (static_cast<s16>(at.cell) == -1)
        return false;
    const f32 distance = target.x - point.x;
    const bool to_right = target.x > self->owner->x;
    UnkNavMeshHit hit(reinterpret_cast<const u32*>(&at), &point);
    UnkMesh_l54c504* mesh = reinterpret_cast<UnkMesh_l54c504*>(NavMeshManager()->navmesh);
    UnkMeshCell_l54c504* cell = reinterpret_cast<UnkMeshCell_l54c504*>(fn_710027a328(mesh->Get(), at.cell));
    UnkNavMeshSideSegment side;
    side = {{0.0f, 0.0f}, {0.0f, 0.0f}, -1.0f};
    fn_71002afea8(cell->Get(), &hit.side, &side);
    const UnkEdge_l54c504* edge = cell->Edge(hit.side);
    CVector2D direction = {1.0f, 0.0f};
    if (!to_right)
        direction = -direction;
    const f32 limit = fabsf(distance);
    const f32 t = Dot(hit.point - side.start, edge->direction) / edge->length;
    const UnkWalk_l54c504 walk = WalkStraight(mesh, hit, t, Dot(direction, edge->direction) > 0.0f, edge, limit,
                                              CVector2D{100.0f, 100.0f});
    return walk.length >= limit;
}

bool fn_710054c504(UnkEmmyAI_b57a3* self_, bool any_link) {
    UnkEmmyAI_l54c504* self = reinterpret_cast<UnkEmmyAI_l54c504*>(self_);
    const bool can_walk = CanWalkToTarget(self, any_link);
    const bool blocked = self->vf_0x868();
    return can_walk && !blocked;
}
