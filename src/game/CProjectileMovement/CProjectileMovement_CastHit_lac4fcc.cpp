// CProjectileMovement unit (tools/tu_map.py unit 1623): checks a step of the projectile, from `from` to `to`, for
// hits. With a collider to check it asks for overlaps at the start where wanted, then sweeps the collider along
// the step; without one it casts the step as a segment. The hits go to the hit check (fn_7100ac5b8c), and what it
// answers is the result.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/math/CVectorOps.h"
#include "base/math/Matrix44.h"
#include "base/math/UnkSegment2D.h"
#include "base/math/Vector3.h"
#include "game/CDroppableComponent.h"
#include "game/CMeleeComponent.h"
#include "game/UnkContact2D.h"
#include "game/UnkGameManager.h"
#include "game/UnkMatrix44_7100078c9c.h"
#include "game/UnkTU2510.h"
#include "game/UnkTU54.h"
#include "game/UnkTU55.h"
#include "game/logic/collision/UnkBvhTreeSweep.h"
#include "game/malloc.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;
using base::math::Matrix44;
using base::math::Vector3;

extern void* g_unk_7101a96350[];

s32 fn_710113912c(void* object);  // the side an actor is on

// What a projectile hits through its collider for damage; the rest is left to the other one.
constexpr u32 kDamageLayers_lac4fcc = 0x814a0;

struct UnkBounds_lac4fcc {
    Vector3 min;
    Vector3 max;

    Vector3 Center() const {
        return Vector3((min.x + max.x) * 0.5f, (min.y + max.y) * 0.5f, (min.z + max.z) * 0.5f);
    }
};

struct UnkColliderShape_lac4fcc {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual UnkBounds_lac4fcc GetBounds(const void* geometry);  // 0x28

    u8 geometry[0x8];  // 0x8, size unknown
};

// A collider, reached through its weak handle.
struct UnkCollider_lac4fcc : UnkWeakTarget {
    virtual void vf_0x30();
    virtual void vf_0x38();
    virtual void vf_0x40();
    virtual void vf_0x48();
    virtual void vf_0x50();
    virtual void vf_0x58();
    virtual void vf_0x60();
    virtual void vf_0x68();
    virtual const Matrix44& GetTransform();  // 0x70

    u8 pad_0x8[0x150];
    UnkColliderShape_lac4fcc* shape;  // 0x158

    UnkShape* Shape() const { return reinterpret_cast<UnkShape*>(shape); }
};
static_assert(__builtin_offsetof(UnkCollider_lac4fcc, shape) == 0x158, "layout");

// A counted reference to a collider's weak handle, handed over by value.
struct UnkColliderRef_lac4fcc {
    WeakHandle* handle;

    UnkColliderRef_lac4fcc(const UnkColliderRef_lac4fcc& other);
    ~UnkColliderRef_lac4fcc();
};

// A counted reference kept in a hit.
struct UnkHitRef_lac4fcc {
    WeakHandle* handle;

    ~UnkHitRef_lac4fcc() {
        WeakHandle* p = handle;
        if (p && --p->ref_count == 0)
            p->vf_0x10();
    }
};

#pragma pack(push, 4)
struct UnkHit_lac4fcc {
    UnkHitRef_lac4fcc object;  // 0x0
    UnkHitRef_lac4fcc source;  // 0x8, the projectile's collider that hit it
    u8 pad_0x10[0x38];
};
static_assert(sizeof(UnkHit_lac4fcc) == 0x48, "layout");

// Up to 32 hits, which the queries fill.
struct UnkHitList_lac4fcc {
    void** vtable;
    u32 count;
    u8 storage[32 * sizeof(UnkHit_lac4fcc)];  // 0xc

    UnkHitList_lac4fcc() : vtable(g_unk_7101a70eb0 + 2), count(0) {}
    ~UnkHitList_lac4fcc() {
        vtable = g_unk_7101a70eb0 + 2;
        DestroyAll();
    }

    UnkHit_lac4fcc* begin() { return reinterpret_cast<UnkHit_lac4fcc*>(storage); }
    UnkHit_lac4fcc* end() { return begin() + count; }

    void DestroyAll() {
        for (u32 i = 0; i < count; ++i)
            begin()[i].~UnkHit_lac4fcc();
    }
    void Clear() {
        DestroyAll();
        count = 0;
    }
};

// The same, kept nearest first to a point.
struct UnkSortedHits_lac4fcc : UnkHitList_lac4fcc {
    Vector3 origin;  // 0x90c

    explicit UnkSortedHits_lac4fcc(const Vector3& from) {
        vtable = g_unk_7101a96350 + 2;
        origin = from;
    }
};
#pragma pack(pop)
static_assert(__builtin_offsetof(UnkSortedHits_lac4fcc, origin) == 0x90c, "layout");

struct UnkCastOwner_lac4fcc {
    u8 pad_0x0[0x268];
    void* side;  // 0x268
};

struct UnkCastDef_lac4fcc {
    u8 pad_0x0[0xe0];
    u32 layers;  // 0xe0
    u8 pad_0xe4[0x14];
    bool use_check_before_cast;  // 0xf8
    u8 pad_0xf9[0xf];
    base::global::CStrId collision_collider;  // 0x108
};

struct UnkCastMovement_lac4fcc {
    u8 pad_0x0[0x30];
    UnkCastOwner_lac4fcc* owner;  // 0x30
    u8 pad_0x38[0x470];
    WeakHandle* collision_collider;  // 0x4a8
    WeakHandle* damage_collider;     // 0x4b0
    u8 pad_0x4b8[0x34];
    Vector3 cast_back_dir;  // 0x4ec
    Vector3 side_dir;       // 0x4f8
    u8 pad_0x504[0xc];
    Vector3 cast_back_limit_pos;  // 0x510
    f32 cast_back_dist;           // 0x51c
    u8 pad_0x520[0x52];
    bool check_overlap;  // 0x572
    u8 pad_0x573;
    u32 overlap_mask;  // 0x574
    u8 pad_0x578[0x50];
    UnkCastDef_lac4fcc* def;  // 0x5c8
};
static_assert(__builtin_offsetof(UnkCastMovement_lac4fcc, cast_back_dist) == 0x51c, "layout");
static_assert(__builtin_offsetof(UnkCastMovement_lac4fcc, def) == 0x5c8, "layout");

// Hands the hits to what they hit; true when one of them stops the projectile.
bool fn_7100ac5b8c(UnkCastMovement_lac4fcc* self, UnkSortedHits_lac4fcc* hits, bool overlap, const Vector3& dir,
                   const Vector3& from, const Vector3& delta);

// The segment the tree casts: its ends and the vector between them.
struct UnkCastSegment_lac4fcc {
    CVector2D a;
    CVector2D b;
    CVector2D delta;

    UnkCastSegment_lac4fcc(f32 ax, f32 ay, f32 bx, f32 by) {
        a.x = ax;
        a.y = ay;
        b.x = bx;
        b.y = by;
        delta.x = bx - ax;
        delta.y = by - ay;
    }
};

// A vector's x and y.
struct UnkPlanar_lac4fcc : CVector2D {
    explicit UnkPlanar_lac4fcc(const Vector3& v) { fn_710007b430(this, reinterpret_cast<const CVector3D*>(&v)); }
};

static inline UnkCollider_lac4fcc* TargetOf(const WeakHandle* handle) {
    return handle ? static_cast<UnkCollider_lac4fcc*>(handle->target) : nullptr;
}

static inline CVector2D operator*(f32 s, const CVector2D& v) { return CVector2D{s * v.x, s * v.y}; }

static inline CVector2D Between(CVector2D to, CVector2D from) { return CVector2D{to.x - from.x, to.y - from.y}; }

static inline Vector3 InPlane(const CVector2D& v) { return Vector3(v.x, v.y, 0.0f); }

// Marks the hits as `collider`'s.
static inline void SetSource(UnkSortedHits_lac4fcc& hits, UnkCollider_lac4fcc* collider) {
    for (UnkHit_lac4fcc& hit : hits)
        fn_710092f0b4(reinterpret_cast<UnkWeakTargetSlot_A5_b63*>(&hit), collider);
}

static inline const UnkMtx44* Addr(const UnkMatrix44_7100078c9c& m) { return reinterpret_cast<const UnkMtx44*>(&m); }
static inline const UnkMtx44* Addr(const Matrix44& m) { return reinterpret_cast<const UnkMtx44*>(&m); }
static inline const Vec2* Addr(const CVector2D& v) { return reinterpret_cast<const Vec2*>(&v); }

bool fn_7100ac4fcc(UnkCastMovement_lac4fcc* self, const Vector3* from, const Vector3* to, bool check_before_cast,
                   bool check_collision, UnkColliderRef_lac4fcc collider) {
    UnkTree* tree = static_cast<UnkTree*>(g_unk_7101d47310->field_0x608->field_0x820);
    if (!tree)
        return false;

    UnkPlanar_lac4fcc start(*from);
    UnkPlanar_lac4fcc end(*to);
    CVector2D dir = end - start;
    Normalize(dir);

    f32 back = self->cast_back_dist;
    if (back > 0.0f) {
        {
            UnkPlanar_lac4fcc back_dir(Vector3(self->cast_back_dir));
            static_cast<CVector2D&>(start) = start - back * back_dir;
        }
        UnkPlanar_lac4fcc side(Vector3(self->side_dir));
        UnkPlanar_lac4fcc limit(Vector3(self->cast_back_limit_pos));
        CVector2D reach = side * 200.0f;
        UnkSegment2D line(reach + limit, limit - reach);
        UnkSegment2D path(start, end);
        UnkContact2D contact = {};
        if (fn_710012be70(&line, &path, reinterpret_cast<UnkContact_710012be70*>(&contact), false, 0.0f))
            fn_710007b444(&start, reinterpret_cast<const UnkVec3*>(&contact.point));
    }

    CVector2D delta = Between(end, start);
    f32 z = (from->z + to->z) * 0.5f;
    s32 stopped = 0;
    {
        UnkSortedHits_lac4fcc hits(Vector3(start.x, start.y, z));

        UnkCollider_lac4fcc* collision = nullptr;
        if (check_collision) {
            bool own = self->def->collision_collider.data != &g_string_pool->empty && TargetOf(self->collision_collider);
            if (own || TargetOf(collider.handle)) {
                WeakHandle** ref = TargetOf(collider.handle) ? &collider.handle : &self->collision_collider;
                collision = TargetOf(*ref);
            }
        }
        UnkCollider_lac4fcc* damage = nullptr;
        if (TargetOf(self->damage_collider)) {
            WeakHandle** ref = TargetOf(collider.handle) ? &collider.handle : &self->damage_collider;
            damage = TargetOf(*ref);
        }

        u32 overlap_layers = self->overlap_mask;
        u32 layers = self->def->layers;
        if (void* side = self->owner->side) {
            switch (fn_710113912c(side)) {
            case 1:
                layers |= 0x81480;
                break;
            case 2:
                layers |= 0x10a0;
                break;
            case 4:
                layers |= 0x80420;
                break;
            }
        }
        u32 damage_overlap_layers = 0;
        u32 damage_layers = 0;
        if (damage) {
            damage_overlap_layers = overlap_layers & kDamageLayers_lac4fcc;
            damage_layers = layers & kDamageLayers_lac4fcc;
            overlap_layers &= ~kDamageLayers_lac4fcc;
            layers &= ~kDamageLayers_lac4fcc;
        }

        if (collision) {
            if (delta.x != 0.0f || delta.y != 0.0f) {
                Vector3 center = collision->shape->GetBounds(collision->shape->geometry).Center();
                hits.origin.x = center.x + hits.origin.x;
                hits.origin.y = center.y + hits.origin.y;
                hits.origin.z = center.z + hits.origin.z;
                bool hit = false;
                {
                    Matrix44 transform;
                    base::math::CopyMatrix(&transform, collision->GetTransform());
                    transform.m[3] = start.x;
                    transform.m[7] = start.y;
                    transform.m[11] = z;

                    if (self->check_overlap) {
                        bool touches = QueryCollisionTreeForTransformedShapeOverlaps(tree, overlap_layers, collision->Shape(), Addr(BuildTranslationMatrixFromVec3(InPlane(start))), &hits, 0);
                        SetSource(hits, collision);
                        if (damage) {
                            touches |= QueryCollisionTreeForTransformedShapeOverlaps(tree, damage_overlap_layers, damage->Shape(), Addr(BuildTranslationMatrixFromVec3(InPlane(start))), &hits, 0);
                            SetSource(hits, damage);
                        }
                        if (touches) {
                            stopped = fn_7100ac5b8c(self, &hits, true, InPlane(dir), InPlane(start), Vector3(0.0f, 0.0f, 0.0f));
                            if (!stopped)
                                hits.Clear();
                        }
                    } else if (check_before_cast || self->def->use_check_before_cast) {
                        bool touches = QueryCollisionTreeForTransformedShapeOverlaps(tree, layers, collision->Shape(), Addr(BuildTranslationMatrixFromVec3(InPlane(start))), &hits, 0);
                        SetSource(hits, collision);
                        if (damage) {
                            touches |= QueryCollisionTreeForTransformedShapeOverlaps(tree, damage_layers, damage->Shape(), Addr(BuildTranslationMatrixFromVec3(InPlane(start))), &hits, 0);
                            SetSource(hits, damage);
                        }
                        if (touches) {
                            stopped = fn_7100ac5b8c(self, &hits, true, InPlane(dir), InPlane(start), Vector3(0.0f, 0.0f, 0.0f));
                            if (!stopped)
                                hits.Clear();
                        }
                    }

                    if (!stopped) {
                        hit = SweepShapeAgainstCollisionTree(tree, layers, collision->Shape(), Addr(transform), Addr(delta * 2.0f), &hits, false);
                        SetSource(hits, collision);
                        if (damage) {
                            hit |= SweepShapeAgainstCollisionTree(tree, damage_layers, damage->Shape(), Addr(transform), Addr(delta * 2.0f), &hits, false);
                            SetSource(hits, damage);
                        }
                    }
                }
                if (hit)
                    stopped = fn_7100ac5b8c(self, &hits, false, InPlane(dir), InPlane(start), InPlane(delta));
            } else {
                bool hit = QueryCollisionTreeForTransformedShapeOverlaps(tree, layers, collision->Shape(), Addr(BuildTranslationMatrixFromVec3(InPlane(start))), &hits, 0);
                SetSource(hits, collision);
                if (damage) {
                    hit |= QueryCollisionTreeForTransformedShapeOverlaps(tree, damage_layers, damage->Shape(), Addr(BuildTranslationMatrixFromVec3(InPlane(start))), &hits, 0);
                    SetSource(hits, damage);
                }
                if (hit) {
                    stopped = fn_7100ac5b8c(self, &hits, true, InPlane(dir), InPlane(start), Vector3(0.0f, 0.0f, 0.0f));
                    if (!stopped)
                        hits.Clear();
                }
            }
        } else {
            CVector2D target = end * 2.0f - start;
            UnkCastSegment_lac4fcc segment(start.x, start.y, target.x, target.y);
            if (fn_7100d5c518(tree, layers, reinterpret_cast<const UnkBox*>(&segment), &hits, 2))
                stopped = fn_7100ac5b8c(self, &hits, false, InPlane(dir), InPlane(start), InPlane(delta));
        }
    }
    return stopped != 0;
}
