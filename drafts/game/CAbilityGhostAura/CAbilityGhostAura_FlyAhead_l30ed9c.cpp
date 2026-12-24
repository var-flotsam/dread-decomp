// CAbilityGhostAura unit: extends the trail over flat ground or through the air: sweeps the shape along the
// direction, goes over or under what is in the way when the navigation mesh allows it, or follows the ground until
// it rises. Names and layouts are placeholders.
#include <math.h>

#include "base/UnkNoArg.h"
#include "base/global/CRntVector.h"
#include "base/math/CVectorOps.h"
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "base/reflection/UnkReflStatics.h"
#include "game/CAbilityGhostAura.h"
#include "game/UnkGameManager.h"
#include "game/UnkSweep2D.h"
#include "game/UnkTU224.h"
#include "game/UnkTU2510.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU365.h"
#include "game/UnkVec3fOps.h"
#include "game/logic/collision/CCapsuleShape2D.h"
#include "game/logic/collision/UnkBvhTreeSweep.h"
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

// One recorded position of the trail, with the distance walked when it was recorded.
struct UnkGhostAuraTrailPoint_l308a90 {
    Vector3 pos;
    f32 walked;
    bool field_0x10;
    bool field_0x11;
};
using UnkGhostAuraTrail_l308a90 = CRntVector<UnkGhostAuraTrailPoint_l308a90>;
bool fn_7100308a90(const Vector3* pos, bool flag, f32* walked, UnkGhostAuraTrail_l308a90* trail);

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
void fn_710030dff4(UnkSelf_710030c0c0* self, void* a1, void* a2, void* a3, u32 a4, void* a5, void* a6, f32 f);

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

// Whether `limit` is walked, all but `left` of it.
static inline bool IsSpent(f32 walked, f32 limit, f32 left) {
    return walked > limit || left <= 0.1f;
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

void fn_710030ed9c(UnkSelf_710030c0c0* self, void* a1, void* a2, void* a3, u32 a4, void* a5, void* a6, f32 f) {
    auto* aura = reinterpret_cast<UnkFlyAura_l30ed9c*>(self);
    auto* shape = static_cast<UnkFlyShape_l30ed9c*>(a1);
    const auto* pos = static_cast<const Vector3*>(a2);
    const auto* dir = static_cast<const Vector3*>(a3);
    auto* walked = static_cast<f32*>(a5);
    auto* trail = static_cast<UnkGhostAuraTrail_l308a90*>(a6);
    if (f <= 0.0f)
        return;
    if (IsSpent(*walked, f, f - *walked))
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
        bool is_low;
        if (low < blocked && low < high) {
            if (remaining > width) {
                at = Vector3(ahead.x * low, ahead.y * low, 0.0f) + *pos - *dir * width;
                fn_7100308a90(&at, false, walked, trail);
            }
            start = up + Along(low_sweep, low);
            walk = &low_walk;
            is_low = true;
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
            is_low = false;
        } else {
            fn_7100308a90(&at, false, walked, trail);
            return;
        }

        Vector3 here = InSpace(start);
        at = here;
        if (walk->points.count == 0)
            return;
        const CVector2D* previous = &PointAt(walk->points, 0);
        for (u32 i = 1; i < walk->points.count; ++i) {
            const CVector2D from = *previous;
            const CVector2D& point = PointAt(walk->points, i);
            const CVector2D delta = point - from;
            previous = &point;
            const f32 rise = Rise(delta);
            if (!is_low) {
                if (fabsf(rise) < 0.999f) {
                    here = InSpace(delta) + here;
                    at = here;
                    const Vector3 below = here - Vector3(0.0f, 1.0f, 0.0f) * aura->height_offset;
                    UnkSweep2D down;
                    SetSegment(down, {here.x, here.y}, {below.x, below.y});
                    UnkFlyProbe_l30ed9c probe(here);
                    if (fn_7100d5c518(tree, mask, reinterpret_cast<const UnkBox*>(&down), &probe, 2)) {
                        here = probe.hit.point + Vector3(0.0f, 1.0f, 0.0f) * aura->height_offset;
                        at = here;
                        fn_7100308a90(&at, false, walked, trail);
                        fn_710030dff4(self, a1, &at, a3, a4, a5, a6, f);
                        return;
                    }
                    fn_7100308a90(&at, false, walked, trail);
                }
            } else if (rise < 0.6f) {
                fn_7100308a90(&at, true, walked, trail);
                fn_710030dff4(self, a1, &at, a3, a4, a5, a6, f);
                return;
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
                        fn_710030dff4(self, a1, &at, a3, a4, a5, a6, f);
                        return;
                    }
                }
                previous = point;
            }

            const Vector3 last = *dir * remaining * reach + *pos - *dir * aura->half_width;
            at = last;
            fn_7100308a90(&at, false, walked, trail);
            const CVector2D from = CVector2D{last.x, last.y} - CVector2D{dir->x, dir->y} * 100.0f;
            const CVector2D to = CVector2D{dir->x, dir->y} * 300.0f + CVector2D{last.x, last.y};
            UnkSweep2D segment;
            SetSegment(segment, from, to);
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
                fn_710030ed9c(self, a1, &at, a3, a4, a5, a6, f);
            }
        } else {
            const Vector3 to = *dir * remaining + *pos;
            fn_7100308a90(&to, false, walked, trail);
        }
    }
}
