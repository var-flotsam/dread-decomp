// CAbilityGhostAura unit: extends the trail over a step or up a wall: probes the navigation mesh below the position,
// walks the sides of its cells along the direction and adds the points found, for as long as the distance asked for
// lasts; past a closed door the search goes on from its other side.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/global/CRntVector.h"
#include "base/math/CVectorOps.h"
#include "base/math/UnkSegment2D.h"
#include "base/math/Vector3.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "base/reflection/UnkReflStatics.h"
#include "game/CAbilityGhostAura.h"
#include "game/UnkGameManager.h"
#include "game/UnkNavMeshCell.h"
#include "game/UnkNavMeshHit.h"
#include "game/UnkNavMeshManager.h"
#include "game/UnkSweep2D.h"
#include "game/UnkTU2510.h"
#include "game/UnkTU362.h"
#include "game/UnkTU363.h"
#include "game/UnkTU365.h"
#include "game/UnkTU55.h"
#include "game/UnkVec3fOps.h"
#include "game/logic/collision/CCapsuleShape2D.h"
#include "game/malloc.h"
#include "game/navmesh/CNavMesh.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::global::CRntVector;
using base::math::CVector2D;
using base::math::CVector3D;
using base::math::Vector3;

extern void* g_unk_7101a22d68[];  // the ray query's vtable

struct UnkDoorEmmyFX;
struct UnkNavMeshPoint_b0252;
struct UnkRefl_fn_7100311f08;
template <>
base::reflection::ReflectedObject* base::reflection::refl_FindTyped<UnkRefl_fn_7100311f08>(void*);
bool fn_71007b5da8(UnkDoorEmmyFX* self);
f32 fn_7100287748(UnkNavMeshPoint_b0252* self, UnkNavMesh* mesh);

// One recorded position of the trail, with the distance walked when it was recorded.
struct UnkGhostAuraTrailPoint_l308a90 {
    Vector3 pos;
    f32 walked;
    bool field_0x10;
    bool field_0x11;
};
using UnkGhostAuraTrail_l308a90 = CRntVector<UnkGhostAuraTrailPoint_l308a90>;
bool fn_7100308a90(const Vector3* pos, bool flag, f32* walked, UnkGhostAuraTrail_l308a90* trail);

// A recorded point of the climb, and whether it is on top of a wall.
struct UnkClimbPoint_l315a18 {
    bool after_wall;
    UnkVec2Result pos;
};

// The callback's captures, all by reference.
struct UnkClimbStep_l315a18 {
    const bool* forward;  // the climb goes from the sides' start points to their end points
    bool* done;
    bool* blocked;  // whether the cell past the last side is blocked
    bool* on_wall;
    bool* landed;
    f32* rise;  // the height climbed on the current wall
    const f32* height;
    const u32* flags;
    bool* falling;
    const CVector2D* direction;
    CRntVector<UnkClimbPoint_l315a18>* points;
};
bool fn_7100315a18(const UnkClimbStep_l315a18* self, const UnkNavMeshCell* cell, const UnkNavMeshEdge* edge);

// The points found, freed when the search ends.
struct UnkClimbPoints_l30dff4 : CRntVector<UnkClimbPoint_l315a18> {
    UnkClimbPoints_l30dff4() : CRntVector(0xf) {}
    ~UnkClimbPoints_l30dff4() { Free(); }
};

struct UnkAuraRecord_l311fe4;
UnkAuraRecord_l311fe4* fn_7100311fe4(CRntVector<UnkAuraRecord_l311fe4>* self, u32 index);

void fn_710030ed9c(UnkSelf_710030c0c0* self, void* a1, void* a2, void* a3, u32 a4, void* a5, void* a6, f32 f);

struct UnkClimbAura_l30dff4 {
    u8 pad_0x0[0x488];
    f32 height_offset;  // 0x488
    u8 pad_0x48c[4];
    f32 half_width;  // 0x490
};

// Sets a segment's ends, and its direction (end - start).
static inline void SetSegment(UnkSweep2D& out, const CVector2D start, const CVector2D end) {
    out.start.x = start.x;
    out.start.y = start.y;
    out.end.x = end.x;
    out.end.y = end.y;
    out.delta.x = end.x - start.x;
    out.delta.y = end.y - start.y;
}

struct UnkClimbComponent_l30dff4 : base::reflection::ReflectedObject {
    u8 pad_0x8[0x28];
    void* entity;  // 0x30
};

// A collider, which a hit's handle refers to.
struct UnkClimbCollider_l30dff4 {
    u8 pad_0x0[0x10];
    UnkClimbComponent_l30dff4* component;  // 0x10
};

struct UnkClimbHitRef_l30dff4 {
    WeakHandle* ptr;

    UnkClimbHitRef_l30dff4() : ptr(nullptr) {}
    ~UnkClimbHitRef_l30dff4() {
        if (WeakHandle* p = ptr) {
            if (--p->ref_count == 0)
                p->vf_0x10();
        }
    }
};

struct UnkClimbHit_l30dff4 {
    UnkClimbHitRef_l30dff4 object;
    UnkClimbHitRef_l30dff4 field_0x8;
    s32 id;
    Vector3 point;
    Vector3 field_0x20;
    Vector3 normal;
    f32 fraction;  // 0x38
    u32 flags;
    u32 field_0x40;

    UnkClimbHit_l30dff4()
        : id(-1), point(0.0f, 0.0f, 0.0f), field_0x20(0.0f, 0.0f, 0.0f), normal(0.0f, 0.0f, 0.0f), fraction(0.0f),
          flags(0), field_0x40(0) {}
};

struct UnkClimbRay_l30dff4 {
    bool field_0x0;
    u8 pad_0x1[7];
    Vector3 origin;      // 0x8
    const Vector3* dir;  // 0x18
    u32 mask;            // 0x20

    UnkClimbRay_l30dff4(const Vector3& o, const Vector3* d) : field_0x0(false), origin(o), dir(d), mask(0x20000000) {}
};

// A query's nearest hit, and the ray it is cast along.
struct UnkClimbRayHit_l30dff4 {
    void** vtable;
    UnkClimbHit_l30dff4 hit;  // 0x8
    UnkClimbRay_l30dff4 ray;  // 0x50

    UnkClimbRayHit_l30dff4(const Vector3& from, const Vector3* dir) : ray(from, dir) { vtable = g_unk_7101a22d68 + 2; }
    ~UnkClimbRayHit_l30dff4() { vtable = g_unk_7101a20ed8 + 2; }
};

// The query, with a second copy of the ray.
struct UnkClimbQuery_l30dff4 : UnkClimbRayHit_l30dff4 {
    UnkClimbRay_l30dff4 field_0x78;

    UnkClimbQuery_l30dff4(Vector3 from, const Vector3* dir) : UnkClimbRayHit_l30dff4(from, dir), field_0x78(from, dir) {}
};
static_assert(sizeof(UnkClimbQuery_l30dff4) == 0xa0, "layout");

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

static inline bool TakeStep(const UnkClimbStep_l315a18& step, const UnkNavMeshCell* cell,
                            const UnkWalkEdge_l311210* edge) {
    return fn_7100315a18(&step, cell, reinterpret_cast<const UnkNavMeshEdge*>(edge));
}

// Whether `limit` is walked, all but a rest too short to matter.
static inline bool IsSpent(const f32& walked, const f32& limit) {
    return walked > limit || limit - walked <= 0.1f;
}

static inline Vector3 ScaledBy(const Vector3& v, const f32& s) {
    return Vector3(v.x * s, v.y * s, v.z * s);
}

static inline void SetHit(UnkNavMeshHit& hit, u16 cell, u8 side, const CVector3D& pos) {
    hit.cell = cell;
    hit.side = side;
    fn_710007b444(&hit.point, reinterpret_cast<const UnkVec3*>(&pos));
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
static inline UnkGhostAuraWalkEnd_l311210 WalkSides(UnkNavMesh* mesh, const UnkNavMeshHit& from, f32 along,
                                                    bool forward, const CVector2D& widths, f32 limit, u32 flags, Step step) {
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
    if (!TakeStep(step, cell, edge))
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
        if (!TakeStep(step, cell, edge))
            break;
        next = UnkNavMeshSideSegment{};
        next.field_0x10 = -1.0f;
        fn_71002afea8(cell, &next_side, &next);
        if (!(limit <= 0.0f || end.distance + edge->length < limit)) {
            const f32 walked = end.distance;
            end.distance = limit;
            const f32 left = limit - walked;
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

static inline UnkClimbPoint_l315a18& PointAt(CRntVector<UnkClimbPoint_l315a18>& points, u32 index) {
    return *reinterpret_cast<UnkClimbPoint_l315a18*>(
        fn_7100311fe4(reinterpret_cast<CRntVector<UnkAuraRecord_l311fe4>*>(&points), index));
}

static inline CVector2D Flat(const UnkVec2Result& v) {
    return {v.x, v.y};
}

static inline const CVector2D& InPlane(const UnkVec2Result& v) {
    return reinterpret_cast<const CVector2D&>(v);
}

static inline void Assign(UnkVec2Result& out, const CVector2D& v) {
    out.x = v.x;
    out.y = v.y;
}

// Scales `v` to unit length, leaving a zero vector as it is.
static inline void NormalizeByReciprocal(CVector2D& v) {
    f32 length = Length(v);
    if (length != 0.0f) {
        f32 inv = 1.0f / length;
        v.x *= inv;
        v.y *= inv;
    }
}

// Adds the climb's points to the trail, going from one to the next, and returns whether the trail grew.
static inline bool FollowClimb(const UnkClimbAura_l30dff4* aura, CRntVector<UnkClimbPoint_l315a18>& points,
                                const Vector3& dir, const CVector3D& from, f32 f, f32 start_walked, const f32& height,
                                Vector3& at, f32* walked, UnkGhostAuraTrail_l308a90* trail) {
    bool moved = false;
    UnkGhostAuraFlat_l311210 heading(reinterpret_cast<const CVector3D&>(dir));
    UnkGhostAuraFlat_l311210 last(from);
    f32 remaining = f - start_walked;
    for (u32 i = 0; i < points.count; ++i) {
        const UnkClimbPoint_l315a18& point = PointAt(points, i);
        CVector2D delta = InPlane(point.pos) - reinterpret_cast<const CVector2D&>(last);
        if (LengthSq(delta) < 1000.0f)
            continue;
        const Vector3 target(point.pos.x, point.pos.y + aura->height_offset, 0.0f);
        const Vector3 way = target - at;
        if (Length(way) < remaining)
            at = target;
        else {
            at = at + ScaledBy(Normalized(way), remaining);
        }
        if (PointAt(points, i).after_wall && trail->count >= 2) {
            at = at - dir * height * 2.0f;
            *walked = trail->data[trail->count - 2].walked;
            --trail->count;
        }
        moved |= fn_7100308a90(&at, !PointAt(points, i).after_wall, walked, trail);
        remaining = f - *walked;
        NormalizeByReciprocal(delta);
        heading.x = delta.x;
        heading.y = delta.y;
        last.x = point.pos.x;
        last.y = point.pos.y;
    }
    return moved;
}

static inline UnkTree* CollisionTree() {
    UnkGameManagerSub_0x608* sub = g_unk_7101d47310->field_0x608;
    return sub ? static_cast<UnkTree*>(sub->field_0x820) : nullptr;
}

// The door effect of the entity that a hit's collider belongs to, if it has one.
static inline UnkDoorEmmyFX* DoorOf(WeakHandle* handle) {
    auto* collider = handle ? reinterpret_cast<UnkClimbCollider_l30dff4*>(handle->target) : nullptr;
    if (!collider)
        return nullptr;
    UnkClimbComponent_l30dff4* component = collider->component;
    if (component && fn_710009d50c(component->refl_GetDynamicClass(), fn_71010c23d0())) {
        if (void* entity = component->entity)
            return reinterpret_cast<UnkDoorEmmyFX*>(base::reflection::refl_FindTyped<UnkRefl_fn_7100311f08>(entity));
    }
    return nullptr;
}

void fn_710030dff4(UnkSelf_710030c0c0* self, void* a1, void* a2, void* a3, u32 a4, void* a5, void* a6, f32 f) {
    auto* aura = reinterpret_cast<UnkClimbAura_l30dff4*>(self);
    const auto* pos = static_cast<const Vector3*>(a2);
    const auto* dir = static_cast<const Vector3*>(a3);
    auto* walked = static_cast<f32*>(a5);
    auto* trail = static_cast<UnkGhostAuraTrail_l308a90*>(a6);
    if (f <= 0.0f)
        return;
    if (IsSpent(*walked, f))
        return;
    UnkNavMesh* mesh = NavMeshManager()->navmesh;
    if (!mesh)
        return;

    UnkSweep2D sweep;
    SetSegment(sweep, {pos->x, pos->y}, CVector2D{pos->x, pos->y} + CVector2D{0.0f, -4000.0f});
    UnkGhostAuraProbe_l311210 probe;
    u32 flags = 0;
    f32 height = fn_7100d60230(a1);
    const f32 start_walked = *walked;
    Vector3 at = *pos;
    if (!fn_7100ebfa7c(NavMeshManager(), &sweep, reinterpret_cast<Result*>(&probe),
                       0.0f, 0, -1.0f))
        return;

    UnkClimbPoints_l30dff4 points;
    UnkGhostAuraFlat_l311210 direction(reinterpret_cast<const CVector3D&>(*dir));
    bool forward = dir->x > 0.0f;
    bool done = false;
    bool blocked = false;
    bool falling = false;
    bool on_wall = false;
    bool landed = false;
    f32 rise = 0.0f;
    UnkNavMeshHit hit;
    SetHit(hit, probe.cell, probe.side, probe.pos);
    const f32 along = fn_7100287748(reinterpret_cast<UnkNavMeshPoint_b0252*>(&hit), mesh);
    UnkGhostAuraWalkEnd_l311210 end =
        WalkSides(mesh, hit, along, forward, CVector2D{180.0f, 180.0f}, fn_7100d60230(a1) + f, 0,
                  UnkClimbStep_l315a18{&forward, &done, &blocked, &on_wall, &landed, &rise, &height, &flags, &falling,
                                       reinterpret_cast<const CVector2D*>(&direction), &points});

    // Keep clear of what ended the walk: take its last stretch back off the points.
    if (done && points.count != 0) {
        f32 rest = aura->half_width;
        if (blocked)
            rest += 100.0f;
        bool more = rest > 0.0f;
        for (u32 i = points.count - 2; i < points.count && more; --i) {
            UnkClimbPoint_l315a18& last = PointAt(points, i + 1);
            UnkClimbPoint_l315a18& before = PointAt(points, i);
            const f32 distance = Length(Flat(last.pos) - Flat(before.pos));
            if (distance > rest) {
                const CVector2D back = Flat(before.pos) - Flat(last.pos);
                const CVector2D moved = Flat(last.pos) + CVector2D{back.x / distance, back.y / distance} * rest;
                Assign(PointAt(points, i + 1).pos, moved);
                more = false;
            } else {
                --points.count;
                rest -= distance;
                more = rest > 0.0f;
            }
        }
        if (more && points.count == 1) {
            const CVector2D first = Flat(PointAt(points, 0).pos);
            UnkGhostAuraFlat_l311210 origin(probe.pos);
            const f32 distance = Length(first - CVector2D{origin.x, origin.y});
            if (distance > rest) {
                const CVector2D back = CVector2D{origin.x, origin.y} - first;
                const CVector2D moved = first + CVector2D{back.x / distance, back.y / distance} * rest;
                Assign(PointAt(points, 0).pos, moved);
            } else {
                points.count = 0;
            }
        }
    }

    const bool moved = points.count != 0 && FollowClimb(aura, points, *dir, probe.pos, f, start_walked, height, at,
                                                                walked, trail);

    const f32 rest = f - *walked;
    if (on_wall && landed && moved) {
        fn_710030ed9c(self, a1, &at, a3, a4, a5, a6, f);
    } else if (done) {
        UnkSweep2D segment;
        const Vector3 back = -*dir;
        const Vector3 from = at - *dir * 100.0f;
        const Vector3 to = *dir * 300.0f + at;
        SetSegment(segment, {from.x, from.y}, {to.x, to.y});
        UnkClimbQuery_l30dff4 query(*pos, &back);
        UnkDoorEmmyFX* door = nullptr;
        if (fn_7100d5c518(CollisionTree(), 0x409, reinterpret_cast<const UnkBox*>(&segment), &query, 2))
            door = DoorOf(query.hit.object.ptr);
        if (door && !fn_71007b5da8(door)) {
            // An open way through: go on from behind it.
            const f32 fraction = query.hit.fraction;
            const CVector2D point =
                CVector2D{fraction * segment.delta.x, fraction * segment.delta.y} + segment.start;
            at = Vector3(point.x, point.y, 0.0f) + *dir * 200.0f;
            fn_7100308a90(&at, false, walked, trail);
            fn_710030dff4(self, a1, &at, a3, a4, a5, a6, f);
        } else if (*walked <= aura->half_width) {
            *walked = 0.0f;
            trail->count = 0;
        }
    } else if (falling && (moved || points.count == 0)) {
        if (rest > 0.0f) {
            fn_7100308a90(&at, false, walked, trail);
            fn_710030ed9c(self, a1, &at, a3, a4, a5, a6, f);
        }
    } else if (rest > 0.0f) {
        const Vector3 to = *dir * rest + at;
        fn_7100308a90(&to, true, walked, trail);
    }
}
