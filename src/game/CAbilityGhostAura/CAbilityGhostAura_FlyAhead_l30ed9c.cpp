// CAbilityGhostAura unit: extends the trail over flat ground or through the air (fn_710030ed9c) or over a step and up
// a wall (fn_710030dff4). In one file with fn_7100308a90, since the original's code shows that the compiler saw that
// both callees only read the position they are given.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>
#include <new>

#include "base/UnkNoArg.h"
#include "base/global/CRntVector.h"
#include "base/math/CVectorOps.h"
#include "base/math/Matrix44.h"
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
#include "game/UnkTU224.h"
#include "game/UnkTU2510.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU362.h"
#include "game/UnkTU363.h"
#include "game/UnkTU365.h"
#include "game/UnkTU55.h"
#include "game/UnkVec3fOps.h"
#include "game/UnkXformNode.h"
#include "game/logic/collision/CCapsuleShape2D.h"
#include "game/logic/collision/UnkBvhTreeSweep.h"
#include "game/malloc.h"
#include "game/navmesh/CNavMesh.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::global::CRntVector;
using base::math::CVector2D;
using base::math::CVector3D;
using base::math::Matrix44;
using base::math::Vector3;

extern void* g_unk_7101a22d68[];  // the ray query's vtable

struct UnkDoorEmmyFX;
struct UnkRefl_fn_7100311f08;
template <>
base::reflection::ReflectedObject* base::reflection::refl_FindTyped<UnkRefl_fn_7100311f08>(void*);
bool fn_71007b5da8(UnkDoorEmmyFX* self);

// One recorded position, with the distance walked when it was recorded.
struct UnkGhostAuraTrailPoint_l308a90 {
    base::math::Vector3 pos;
    f32 walked;
    bool field_0x10;
    bool field_0x11;

    UnkGhostAuraTrailPoint_l308a90(const base::math::Vector3& pos, f32 walked, bool flag)
        : pos(pos), walked(walked), field_0x10(flag), field_0x11(false) {}
};

using UnkGhostAuraTrail_l308a90 = base::global::CRntVector<UnkGhostAuraTrailPoint_l308a90>;

// CRntVector's append, growing to the next multiple of the step when full.
static void Append(UnkGhostAuraTrail_l308a90* trail, const UnkGhostAuraTrailPoint_l308a90& value) {
    u32 n = trail->count;
    u32 cap = trail->capacity;
    u32 new_capacity = cap;
    if (cap <= n && trail->step != 0)
        new_capacity = (n / trail->step + 1) * trail->step;
    if ((s32)n >= (s32)new_capacity)
        for (;;) {
        }
    UnkGhostAuraTrailPoint_l308a90* p;
    if (cap < new_capacity) {
        p = static_cast<UnkGhostAuraTrailPoint_l308a90*>(
            trail->allocator->Allocate((u64)new_capacity * sizeof(UnkGhostAuraTrailPoint_l308a90), 8, trail->flags));
        if (trail->data) {
            UnkGhostAuraTrailPoint_l308a90* src = trail->data;
            UnkGhostAuraTrailPoint_l308a90* dst = p;
            for (u32 i = 0; i < trail->count; ++i, ++dst, ++src)
                new (dst) UnkGhostAuraTrailPoint_l308a90(*src);
            trail->allocator->Free(trail->data);
        }
        n = trail->count;
        trail->data = p;
        trail->capacity = new_capacity;
    } else {
        p = trail->data;
    }
    new (&p[n]) UnkGhostAuraTrailPoint_l308a90(value);
    ++trail->count;
}

// Appends a position to the trail when it lies more than 0.1 from the last one, adding the step to the distance
// walked.
bool fn_7100308a90(const base::math::Vector3* pos, bool flag, f32* walked, UnkGhostAuraTrail_l308a90* trail) {
    if (trail->count == 0)
        return false;
    f32 step = Distance(trail->data[trail->count - 1].pos, *pos);
    if (!(step > 0.1f))
        return false;
    *walked += step;
    UnkGhostAuraTrailPoint_l308a90 point(*pos, *walked, flag);
    Append(trail, point);
    return true;
}

// A point reached, or a side's normal.
struct UnkFlyPoint_l30ed9c {
    f32 x;
    f32 y;

    UnkFlyPoint_l30ed9c() : x(0.0f), y(0.0f) {}
    UnkFlyPoint_l30ed9c(const UnkFlyPoint_l30ed9c& o) : x(o.x), y(o.y) {}
};

struct UnkFlyPoints_l30ed9c : CRntVector<UnkFlyPoint_l30ed9c> {
    UnkFlyPoints_l30ed9c() : CRntVector(0xf) {}
    ~UnkFlyPoints_l30ed9c() { Free(); }
};

// A walk along the mesh: its length, the points reached and the normals of the sides crossed.
struct UnkFlyWalk_l30ed9c {
    f32 length = -1.0f;
    UnkFlyPoints_l30ed9c points;   // 0x8
    UnkFlyPoints_l30ed9c normals;  // 0x30
};
static_assert(__builtin_offsetof(UnkFlyWalk_l30ed9c, normals) == 0x30, "layout");

// Both walks have the same layout: the first goes the sweep's way, the second back.
struct UnkGhostAuraWalk_l31526c;
struct UnkSideWalk_l315658;
f32 fn_7100311210(UnkNoArg self, const UnkSweep2D* sweep, f32 range, f32 half_width, f32 max_distance,
                  UnkGhostAuraWalk_l31526c* walk, UnkSideWalk_l315658* back_walk);

bool fn_710030dda8(UnkSelf_710030c0c0* self, void* a2);
void fn_710030dff4(UnkSelf_710030c0c0* self, void* a1, void* a2, void* a3, f32 f, u32 a4, void* a5, void* a6);

// The side of what is in the way that the dash takes.
enum UnkFlySide_l30ed9c {
    kLowSide,
    kHighSide,
};

struct UnkFlyAura_l30ed9c {
    u8 pad_0x0[0x488];
    f32 height_offset;  // 0x488
    u8 pad_0x48c[4];
    f32 half_width;  // 0x490
};

struct UnkFlyMovement_l30ed9c {
    u8 pad_0x0[0x3d0];
    u32 mask;
};

struct UnkFlyPlayer_l30ed9c {
    u8 pad_0x0[0x1f8];
    UnkFlyMovement_l30ed9c* movement;
};

struct UnkFlyTunables_l30ed9c {
    u8 pad_0x0[0x60];
    f32 clearance;  // 0x60
};

struct UnkFlyShape_l30ed9c {
    void* vtable;
    Matrix44 transform;  // 0x8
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

struct UnkFlyComponent_l30ed9c : base::reflection::ReflectedObject {
    u8 pad_0x8[0x28];
    void* entity;  // 0x30
};

// A collider, which a hit's handle refers to.
struct UnkFlyCollider_l30ed9c {
    u8 pad_0x0[0x10];
    UnkFlyComponent_l30ed9c* component;  // 0x10
};

struct UnkFlyHitRef_l30ed9c {
    WeakHandle* ptr;

    UnkFlyHitRef_l30ed9c() : ptr(nullptr) {}
    ~UnkFlyHitRef_l30ed9c() {
        if (WeakHandle* p = ptr) {
            if (--p->ref_count == 0)
                p->vf_0x10();
        }
    }
};

struct UnkFlyHit_l30ed9c {
    UnkFlyHitRef_l30ed9c object;
    UnkFlyHitRef_l30ed9c field_0x8;
    s32 id;
    Vector3 point;
    Vector3 field_0x20;
    Vector3 normal;
    f32 fraction;  // 0x38
    u32 flags;
    u32 field_0x40;

    UnkFlyHit_l30ed9c()
        : id(-1), point(0.0f, 0.0f, 0.0f), field_0x20(0.0f, 0.0f, 0.0f), normal(0.0f, 0.0f, 0.0f), fraction(0.0f),
          flags(0), field_0x40(0) {}
};

struct UnkFlyRay_l30ed9c {
    bool field_0x0;
    u8 pad_0x1[7];
    Vector3 origin;      // 0x8
    const Vector3* dir;  // 0x18
    u32 mask;            // 0x20

    UnkFlyRay_l30ed9c(const Vector3& o, const Vector3* d) : field_0x0(false), origin(o), dir(d), mask(0x20000000) {}
};

// A query's nearest hit, and the ray it is cast along.
struct UnkFlyRayHit_l30ed9c {
    void** vtable;
    UnkFlyHit_l30ed9c hit;  // 0x8
    UnkFlyRay_l30ed9c ray;  // 0x50

    UnkFlyRayHit_l30ed9c(const Vector3& from, const Vector3* dir) : ray(from, dir) { vtable = g_unk_7101a22d68 + 2; }
    ~UnkFlyRayHit_l30ed9c() { vtable = g_unk_7101a20ed8 + 2; }
};

// The query, with a second copy of the ray.
struct UnkFlyQuery_l30ed9c : UnkFlyRayHit_l30ed9c {
    UnkFlyRay_l30ed9c field_0x78;

    UnkFlyQuery_l30ed9c(Vector3 from, const Vector3* dir) : UnkFlyRayHit_l30ed9c(from, dir), field_0x78(from, dir) {}
};
static_assert(sizeof(UnkFlyQuery_l30ed9c) == 0xa0, "layout");

// A query's nearest hit, and the point it is cast from.
struct UnkFlyProbe_l30ed9c {
    void** vtable;
    UnkFlyHit_l30ed9c hit;  // 0x8
    bool field_0x50;
    u8 pad_0x51[7];
    Vector3 origin;  // 0x58
    u64 field_0x68;

    explicit UnkFlyProbe_l30ed9c(Vector3 from) {
        vtable = g_unk_7101a20fa8 + 2;
        field_0x50 = false;
        origin = from;
        field_0x68 = 0;
    }
    ~UnkFlyProbe_l30ed9c() { vtable = g_unk_7101a20ed8 + 2; }
};
static_assert(__builtin_offsetof(UnkFlyProbe_l30ed9c, field_0x68) == 0x68, "layout");

// A point of the mesh plane, from one in space.
struct UnkGhostAuraFlat_l311210 {
    f32 x;
    f32 y;

    explicit UnkGhostAuraFlat_l311210(const CVector3D& v) { fn_710007b430(reinterpret_cast<CVector2D*>(this), &v); }
    operator const UnkVec2Result&() const { return reinterpret_cast<const UnkVec2Result&>(*this); }
};

static inline CVector2D& PointAt(UnkFlyPoints_l30ed9c& points, u32 index) {
    return *reinterpret_cast<CVector2D*>(
        fn_710019cf9c(reinterpret_cast<UnkFrameVector<UnkFramePair>*>(static_cast<CRntVector<UnkFlyPoint_l30ed9c>*>(&points)), index));
}

// The point `t` of the way along a segment.
static inline CVector2D Along(const UnkSweep2D& segment, f32 t) {
    return segment.delta * t + segment.start;
}

static inline Vector3 InSpace(const CVector2D& v) {
    return Vector3(v.x, v.y, 0.0f);
}

static inline const CVector2D& InPlane(const UnkGhostAuraFlat_l311210& v) {
    return reinterpret_cast<const CVector2D&>(v);
}

static inline void MoveTo(Matrix44& out, const Vector3 v) {
    out.m[3] = v.x;
    out.m[7] = v.y;
    out.m[11] = v.z;
}

// How much the way between two points goes up: 1 for straight up.
static inline f32 Rise(const CVector2D& way) {
    return Dot(Normalized(InSpace(way)), Vector3(0.0f, 1.0f, 0.0f));
}

static inline f32 WalkSides(const UnkSweep2D& sweep, f32 range, f32 half_width, f32 max_distance,
                            UnkFlyWalk_l30ed9c* walk, UnkFlyWalk_l30ed9c* back_walk) {
    return fn_7100311210(UnkNoArg(), &sweep, range, half_width, max_distance,
                         reinterpret_cast<UnkGhostAuraWalk_l31526c*>(walk),
                         reinterpret_cast<UnkSideWalk_l315658*>(back_walk));
}

static inline UnkTree* CollisionTree() {
    UnkGameManagerSub_0x608* sub = g_unk_7101d47310->field_0x608;
    return sub ? static_cast<UnkTree*>(sub->field_0x820) : nullptr;
}

// The door effect of the entity that a hit's collider belongs to, if it has one.
static inline UnkDoorEmmyFX* DoorOf(WeakHandle* handle) {
    auto* collider = handle ? reinterpret_cast<UnkFlyCollider_l30ed9c*>(handle->target) : nullptr;
    if (!collider)
        return nullptr;
    UnkFlyComponent_l30ed9c* component = collider->component;
    if (component && fn_710009d50c(component->refl_GetDynamicClass(), fn_71010c23d0())) {
        if (void* entity = component->entity)
            return reinterpret_cast<UnkDoorEmmyFX*>(base::reflection::refl_FindTyped<UnkRefl_fn_7100311f08>(entity));
    }
    return nullptr;
}

struct UnkNavMeshPoint_b0252;
f32 fn_7100287748(UnkNavMeshPoint_b0252* self, UnkNavMesh* mesh);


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

void fn_710030ed9c(UnkSelf_710030c0c0* self, void* a1, void* a2, void* a3, f32 f, u32 a4, void* a5, void* a6);

struct UnkClimbAura_l30dff4 {
    u8 pad_0x0[0x488];
    f32 height_offset;  // 0x488
    u8 pad_0x48c[4];
    f32 half_width;  // 0x490
};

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
        else
            at = at + Normalized(way) * remaining;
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

void fn_710030dff4(UnkSelf_710030c0c0* self, void* a1, void* a2, void* a3, f32 f, u32 a4, void* a5, void* a6) {
    auto* aura = reinterpret_cast<UnkClimbAura_l30dff4*>(self);
    const auto* pos = static_cast<const Vector3*>(a2);
    const auto* dir = static_cast<const Vector3*>(a3);
    auto* walked = static_cast<f32*>(a5);
    auto* trail = static_cast<UnkGhostAuraTrail_l308a90*>(a6);
    if (f <= 0.0f)
        return;
    if (*walked > f || f - *walked <= 0.1f)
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
        fn_710030ed9c(self, a1, &at, a3, f, a4, a5, a6);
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
            fn_710030dff4(self, a1, &at, a3, f, a4, a5, a6);
        } else if (*walked <= aura->half_width) {
            *walked = 0.0f;
            trail->count = 0;
        }
    } else if (falling && (moved || points.count == 0)) {
        if (rest > 0.0f) {
            fn_7100308a90(&at, false, walked, trail);
            fn_710030ed9c(self, a1, &at, a3, f, a4, a5, a6);
        }
    } else if (rest > 0.0f) {
        const Vector3 to = *dir * rest + at;
        fn_7100308a90(&to, true, walked, trail);
    }
}

void fn_710030ed9c(UnkSelf_710030c0c0* self, void* a1, void* a2, void* a3, f32 f, u32 a4, void* a5, void* a6) {
    auto* aura = reinterpret_cast<UnkFlyAura_l30ed9c*>(self);
    auto* shape = static_cast<UnkFlyShape_l30ed9c*>(a1);
    const auto* pos = static_cast<const Vector3*>(a2);
    const auto* dir = static_cast<const Vector3*>(a3);
    auto* walked = static_cast<f32*>(a5);
    auto* trail = static_cast<UnkGhostAuraTrail_l308a90*>(a6);
    if (f <= 0.0f)
        return;
    if (*walked > f || f - *walked <= 0.1f)
        return;
    UnkTree* tree = CollisionTree();
    if (!tree)
        return;

    auto* player = reinterpret_cast<UnkFlyPlayer_l30ed9c*>(fn_7100dec788(g_unk_7101d47310));
    const f32 remaining = f - *walked;
    const u32 mask = player->movement->mask;
    UnkGhostAuraFlat_l311210 ahead(reinterpret_cast<const CVector3D&>(static_cast<const Vector3&>(*dir * remaining)));
    const f32 radius = fn_7100d60230(a1);
    const f32 margin = radius + fn_7100d60238(a1) + 0.1f;
    Matrix44 transform = {};
    transform.m[15] = 1.0f;
    transform.m[10] = 1.0f;
    transform.m[5] = 1.0f;
    transform.m[0] = 1.0f;
    MoveTo(transform, *pos);
    const Vector3 back = -*dir;
    UnkFlyQuery_l30ed9c query(*pos, &back);
    if (SweepShapeAgainstCollisionTree(tree, mask, static_cast<UnkShape*>(a1),
                                       reinterpret_cast<const UnkMtx44*>(&transform),
                                       reinterpret_cast<const Vec2*>(&ahead), &query, false)) {
        // Something is in the way: up to it, then past it on the side that is nearer.
        const Vector3 way = query.hit.point - *pos;
        const f32 distance = Length(way);
        const f32 width = radius * 2.0f;
        const Vector3 toward = Normalized(way);
        Vector3 at = *pos + *dir * (distance * Dot(toward, *dir)) + *dir * -fn_7100d60230(a1);
        fn_710030dda8(self, a2);  // called, and its result not used
        const Vector3 offset(shape->transform.m[3], shape->transform.m[7], shape->transform.m[11]);
        const CVector2D up = CVector2D{0.0f, 1.0f} * margin;
        UnkGhostAuraFlat_l311210 base(reinterpret_cast<const CVector3D&>(static_cast<const Vector3&>(offset + *pos)));
        UnkSweep2D high_sweep;
        SetSegment(high_sweep, up + InPlane(base), up + InPlane(base) + InPlane(ahead));
        UnkSweep2D middle_sweep;
        SetSegment(middle_sweep, InPlane(base), InPlane(base) + InPlane(ahead));
        UnkSweep2D low_sweep;
        SetSegment(low_sweep, InPlane(base) - up, InPlane(base) - up + InPlane(ahead));
        UnkFlyWalk_l30ed9c high_walk;
        UnkFlyWalk_l30ed9c low_walk;
        const f32 high = WalkSides(high_sweep, remaining + radius, radius, margin, nullptr, &high_walk);
        const f32 blocked = WalkSides(middle_sweep, remaining + radius, radius, margin, nullptr, nullptr);
        const f32 low = WalkSides(low_sweep, remaining + radius, radius, margin, &low_walk, nullptr);

        CVector2D start;
        UnkFlyWalk_l30ed9c* walk;
        UnkFlySide_l30ed9c side;
        if (low < blocked && low < high) {
            if (remaining > width) {
                at = Vector3(ahead.x * low, ahead.y * low, 0.0f) + *pos - *dir * width;
                fn_7100308a90(&at, false, walked, trail);
            }
            start = up + Along(low_sweep, low);
            walk = &low_walk;
            side = kLowSide;
        } else if (high < blocked && high < low) {
            if (remaining > width) {
                at = Vector3(ahead.x * high, ahead.y * high, 0.0f) + *pos - *dir * width;
                fn_7100308a90(&at, false, walked, trail);
            }
            start = Along(high_sweep, high) - up;
            const UnkFlyPoint_l30ed9c& normal = high_walk.normals.GrowAt(0);
            const f32 clearance =
                reinterpret_cast<const UnkFlyTunables_l30ed9c&>(g_tunable_ability_ghost_aura).clearance;
            start = start + CVector2D{normal.x, normal.y} * clearance;
            walk = &high_walk;
            side = kHighSide;
        } else {
            fn_7100308a90(&at, false, walked, trail);
            return;
        }

        at = InSpace(start);
        if (walk->points.count == 0)
            return;
        const CVector2D* previous = &PointAt(walk->points, 0);
        for (u32 i = 1; i < walk->points.count; ++i) {
            const CVector2D from = *previous;
            const CVector2D& point = PointAt(walk->points, i);
            const CVector2D delta = point - from;
            previous = &point;
            const f32 rise = Rise(delta);
            switch (side) {
            case kLowSide:
                if (rise < 0.6f) {
                    fn_7100308a90(&at, true, walked, trail);
                    fn_710030dff4(self, a1, &at, a3, f, a4, a5, a6);
                    return;
                }
                break;
            case kHighSide:
                if (fabsf(rise) < 0.999f) {
                    at = InSpace(delta) + at;
                    const Vector3 below = at - Vector3(0.0f, 1.0f, 0.0f) * aura->height_offset;
                    UnkSweep2D down;
                    SetSegment(down, {at.x, at.y}, {below.x, below.y});
                    UnkFlyProbe_l30ed9c probe(at);
                    if (fn_7100d5c518(tree, mask, reinterpret_cast<const UnkBox*>(&down), &probe, 2)) {
                        at = probe.hit.point + Vector3(0.0f, 1.0f, 0.0f) * aura->height_offset;
                        fn_7100308a90(&at, false, walked, trail);
                        fn_710030dff4(self, a1, &at, a3, f, a4, a5, a6);
                        return;
                    }
                    fn_7100308a90(&at, false, walked, trail);
                }
                break;
            }
        }
    } else {
        // Nothing in the way: along the ground, until it rises.
        UnkFlyWalk_l30ed9c walk;
        const Vector3 lift = Vector3(0.0f, 1.0f, 0.0f) * aura->height_offset * 1.2f;
        UnkGhostAuraFlat_l311210 base(reinterpret_cast<const CVector3D&>(static_cast<const Vector3&>(*pos - lift)));
        UnkSweep2D sweep;
        SetSegment(sweep, InPlane(base), InPlane(base) + InPlane(ahead));
        const f32 reach = WalkSides(sweep, remaining + radius, radius, margin, &walk, nullptr);
        if (reach < 3.40282347e+38f) {
            const UnkFlyPoint_l30ed9c& first = walk.points.GrowAt(0);
            CVector2D previous = {first.x, first.y};
            Vector3 at = lift + InSpace(Along(sweep, reach));
            for (u32 i = 1; i < walk.points.count; ++i) {
                const CVector2D& point = PointAt(walk.points, i);
                if (Rise(point - previous) < 0.6f) {
                    // The top of the rise: is there ground to stand on?
                    const Vector3 top = *dir * fn_7100d60230(a1) + at;
                    const Vector3 bottom = *dir * fn_7100d60230(a1) + at - lift;
                    UnkSweep2D down;
                    SetSegment(down, {top.x, top.y}, {bottom.x, bottom.y});
                    UnkFlyProbe_l30ed9c probe(at);
                    if (fn_7100d5c518(tree, mask, reinterpret_cast<const UnkBox*>(&down), &probe, 2)) {
                        at = probe.hit.point + Vector3(0.0f, 1.0f, 0.0f) * aura->height_offset;
                        fn_7100308a90(&at, true, walked, trail);
                        fn_710030dff4(self, a1, &at, a3, f, a4, a5, a6);
                        return;
                    }
                }
                previous = point;
            }

            at = *dir * remaining * reach + *pos - *dir * aura->half_width;
            fn_7100308a90(&at, false, walked, trail);
            const Vector3 from = at - *dir * 100.0f;
            const Vector3 to = *dir * 300.0f + at;
            UnkSweep2D segment;
            SetSegment(segment, {from.x, from.y}, {to.x, to.y});
            UnkFlyQuery_l30ed9c door_query(*pos, &back);
            UnkDoorEmmyFX* door = nullptr;
            if (fn_7100d5c518(tree, 0x409, reinterpret_cast<const UnkBox*>(&segment), &door_query, 2))
                door = DoorOf(door_query.hit.object.ptr);
            if (door && !fn_71007b5da8(door)) {
                // An open way through: go on from behind it.
                const f32 fraction = door_query.hit.fraction;
                const CVector2D point =
                    CVector2D{fraction * segment.delta.x, fraction * segment.delta.y} + segment.start;
                at = InSpace(point) + *dir * 200.0f;
                fn_710030ed9c(self, a1, &at, a3, f, a4, a5, a6);
            }
        } else {
            const Vector3 to = *dir * remaining + *pos;
            fn_7100308a90(&to, false, walked, trail);
        }
    }
}
