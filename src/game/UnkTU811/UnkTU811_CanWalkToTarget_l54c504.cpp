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
#include "base/math/UnkSegment2D.h"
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
#include "game/UnkSweep2D.h"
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
    Vector3 angles;   // 0x28
    u8 pad_0x34[0x100 - 0x34];

    UnkLink_l54c504() { fn_71002b57bc(Object()); }
    ~UnkLink_l54c504() { fn_71002b6094(Object()); }
    UnkLink_l54c504& operator=(const UnkLink_l54c504& other) {
        fn_71002b5c90(Object(), reinterpret_cast<const UnkObject_0x100*>(&other));
        return *this;
    }
    bool IsValid() const { return from != -1 && to != -1; }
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

    bool HasLink() const { return has_link; }
    Vector3 Up() { return reinterpret_cast<Vector3 (*)(UnkMovement_l54c504*)>(vtable[0x280 / 8])(this); }
};
static_assert(__builtin_offsetof(UnkMovement_l54c504, has_link) == 0x1970, "layout");

struct UnkOwner_l54c504 {
    u8 pad_0x0[0x44];
    f32 x;  // 0x44
    u8 pad_0x48[0x218 - 0x48];
    UnkMovement_l54c504* movement;     // 0x218
    UnkAnimationComponent* animation;  // 0x220

    UnkMovement_l54c504* Movement() const { return movement; }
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

// What fn_7100ebfa7c finds: no cell (0xffff) and no side (0xff) until then.
struct UnkSweepHit_l54c504 {
    u16 cell;
    u8 side;
    CVector3D point;  // 0x4
    CVector3D field_0x10;
    CVector3D normal;  // 0x1c
    f32 fraction;
    f32 field_0x2c;

    UnkSweepHit_l54c504()
        : cell(0xffff), side(0xff), point{0.0f, 0.0f, 0.0f}, field_0x10{0.0f, 0.0f, 0.0f}, normal{0.0f, 0.0f, 0.0f},
          fraction(0.0f), field_0x2c(0.0f) {}
};
static_assert(sizeof(UnkSweepHit_l54c504) == 0x30, "layout");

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

// Where a walk along the sides ends.
struct UnkWalkEnd_l54c504 {
    u16 cell;
    u8 side;
    CVector2D point;  // 0x4
    f32 distance;     // 0xc

    UnkWalkEnd_l54c504() { fn_71002878dc(reinterpret_cast<UnkMsg_b152*>(this)); }
    ~UnkWalkEnd_l54c504() { fn_7100287954(reinterpret_cast<UnkMsg_b152*>(this)); }

    void MoveTo(const CVector2D& to) {
        const UnkVec2Result p = reinterpret_cast<const UnkVec2Result&>(to);
        point.x = p.x;
        point.y = p.y;
    }
};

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

// Turns `m` by three angles.
inline void Rotate(Matrix44* m, const Vector3& angles) {
    base::math::CopyMatrix(m, fn_71000127c8(fn_7100078e54(angles.x, angles.y, angles.z), *m));
}

// The rotation by three angles.
struct UnkRotation_l54c504 {
    Matrix44 matrix;

    explicit UnkRotation_l54c504(const Vector3& angles) {
        for (u32 row = 0; row < 4; ++row) {
            for (u32 column = 0; column < 4; ++column)
                matrix.m[row * 4 + column] = 0.0f;
        }
        matrix.m[15] = 1.0f;
        matrix.m[10] = 1.0f;
        matrix.m[5] = 1.0f;
        matrix.m[0] = 1.0f;
        Rotate(&matrix, angles);
    }
    CVector2D Up() const { return {matrix.m[1], matrix.m[5]}; }
};

// The point of the side that a walk reaches last.
static inline const CVector2D& FarPoint(const UnkNavMeshSideSegment& segment, bool forward) {
    return forward ? segment.end : segment.start;
}

// Walks the sides from a point `along` the side of `from`, for as long as `step` takes each side, until the sides end
// or the walk is `limit` long (0 for no limit).
template <class Step>
static inline UnkWalkEnd_l54c504 WalkSides(UnkMesh_l54c504* mesh, const UnkNavMeshHit& from, f32 along, f32 limit,
                                           const bool& forward, const CVector2D& widths, const u32& flags, Step step) {
    UnkWalkEnd_l54c504 end;
    if (!from.IsValid())
        return end;
    UnkMeshCell_l54c504* cell = mesh->Cell(from.cell);
    const UnkEdge_l54c504* edge = cell->Edge(from.side);
    UnkNavMeshSideSegment segment;
    segment = {{0.0f, 0.0f}, {0.0f, 0.0f}, -1.0f};
    fn_71002afea8(cell->Get(), &from.side, &segment);
    const CVector2D way = segment.end - segment.start;
    const CVector2D offset = {along * way.x, along * way.y};
    end.distance = 0.0f;
    end.cell = from.cell;
    end.side = from.side;
    end.point = segment.start + offset;
    if (!step(cell, edge))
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
        UnkNavMeshSideSegment next;
        const CVector2D& corner = forward ? next.end : next.start;
        u16 next_cell = 0xffff;
        u8 next_side = 0xff;
        if (!fn_710027c460(mesh->Get(), at_cell, at_side, forward, &widths, flags, &next_cell, &next_side))
            break;
        cell = mesh->Cell(next_cell);
        edge = cell->Edge(next_side);
        if (!step(cell, edge))
            break;
        next = {{0.0f, 0.0f}, {0.0f, 0.0f}, -1.0f};
        fn_71002afea8(cell->Get(), &next_side, &next);
        if (!(limit <= 0.0f || end.distance + edge->length < limit)) {
            f32 left = limit - end.distance;
            end.distance = limit;
            const CVector2D delta = {left * edge->direction.x, left * edge->direction.y};
            end.point = forward ? next.start + delta : next.end - delta;
            end.cell = next_cell;
            end.side = next_side;
            return end;
        }
        end.distance = edge->length + end.distance;
        end.MoveTo(corner);
        at_side = next_side;
        at_cell = next_cell;
        end.cell = at_cell;
        end.side = at_side;
    }
    return end;
}

// A point or direction whose copies go field by field.
struct UnkPoint_l54c504 : CVector2D {
    UnkPoint_l54c504(f32 x_, f32 y_) {
        x = x_;
        y = y_;
    }
    UnkPoint_l54c504(const UnkPoint_l54c504& other) {
        x = other.x;
        y = other.y;
    }
    UnkPoint_l54c504 operator-() const { return UnkPoint_l54c504(-x, -y); }
};

static inline bool CanWalkToTarget(UnkEmmyAI_l54c504* self, bool any_link) {
    if (!self->has_target)
        return false;
    UnkMovement_l54c504* movement = self->owner->Movement();
    CVector2D point = {0.0f, 0.0f};
    UnkCellSide_l54c504 at;
    bool found = false;
    if ((any_link || fn_710117b348(self->owner->animation, fn_7100c15438())) && fn_71010cc3a4(movement) == 4) {
        // At the end of its smart link, when the side there is level.
        UnkLink_l54c504 link;
        if (movement->HasLink())
            link = movement->link;
        if (movement->HasLink() && link.IsValid()) {
            const CVector2D end = link.point;
            const UnkRotation_l54c504 frame(link.angles);
            const CVector2D up = frame.Up();
            const UnkSweep_l54c504 sweep(end, end - up * 90.0f);
            UnkSweepHit_l54c504 result;
            if (fn_7100ebfa7c(NavMeshManager(), reinterpret_cast<const UnkSweep2D*>(&sweep),
                              reinterpret_cast<Result*>(&result), 90.0f, 0, -1.0f)) {
                found = result.normal.y >= 0.99f;
                fn_710007b444(&point, reinterpret_cast<const UnkVec3*>(&result.point));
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
    const UnkPoint_l54c504 right(1.0f, 0.0f);
    const UnkPoint_l54c504 direction = to_right ? right : -right;
    const f32 t = Dot(hit.point - side.start, edge->direction) / edge->length;
    const bool forward = Dot(direction, edge->direction) > 0.0f;
    const f32 limit = fabsf(distance);
    const UnkWalkEnd_l54c504 end =
        WalkSides(mesh, hit, t, limit, forward, CVector2D{100.0f, 100.0f}, 0,
                  [edge](UnkMeshCell_l54c504* next, const UnkEdge_l54c504* next_edge) {
                      return !fn_71002b005c(next->Get()) && Dot(next_edge->direction, edge->direction) > 0.99f;
                  });
    return end.distance >= limit;
}

bool fn_710054c504(UnkEmmyAI_b57a3* self_, bool any_link) {
    UnkEmmyAI_l54c504* self = reinterpret_cast<UnkEmmyAI_l54c504*>(self_);
    const bool can_walk = CanWalkToTarget(self, any_link);
    const bool blocked = self->vf_0x868();
    return can_walk && !blocked;
}
