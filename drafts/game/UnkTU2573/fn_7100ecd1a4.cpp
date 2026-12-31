// build-flags: debug-info
// Unit 2573 (no reliable name): sweeps an attack from one point to another, collects what it touches (or the
// player's shield when one is up), nearest first, and hands each hit to the attack's hit handlers until one stops
// it.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>
#include <new>

#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "base/math/UnkZeroVector3.h"
#include "base/math/Vector3.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAbilityEnergyWave.h"
#include "game/CDroppableComponent.h"
#include "game/CShotManager/CTunableShotManager.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkGameManager.h"
#include "game/UnkLavaDropsShape_A2_b71.h"
#include "game/UnkTU2510.h"
#include "game/UnkVec3fOps.h"
#include "game/UnkVisitResult_b0040.h"
#include "game/logic/collision/CCollider.h"
#include "game/logic/collision/UnkBvhTreeSweep.h"
#include "game_s2/UnkRefPtr.h"
#include "game_s2/WeakHandle.h"
#include "reflected/CBaseTriggerComponent.h"
#include "reflected/CCharClassAutoexplodeProjectile3DTrack.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;
using base::math::Matrix44;
using base::math::Vector3;
using base::reflection::CClass;
using base::reflection::ReflectedObject;

struct UnkEntry_7100abbd40;
struct UnkCmp_7100abbd40;
struct UnkHitAttack_ecee50;
struct UnkHitActor_ecee50;
struct UnkHitInfo_ecee50;
struct UnkTileAttack_ecebf4;
struct UnkTileGroupRef_ecebf4;
struct UnkTileHitInfo_ecebf4;
struct UnkAttack_lecd1a4;
struct UnkHit_lecd1a4;

extern void* g_unk_7101a96350[];
__attribute__((visibility("hidden"))) extern const u32 g_unk_710164beac[];

void fn_7100abbd40(UnkEntry_7100abbd40*, UnkEntry_7100abbd40*, UnkCmp_7100abbd40&);
// The original's unit defines these two, so the compiler knows that they don't keep the addresses of the two vectors;
// noescape says so here.
s32 fn_7100ecee50(UnkHitAttack_ecee50* self, UnkHitActor_ecee50* actor, __attribute__((noescape)) const u32* pos,
                  __attribute__((noescape)) const u32* dir, UnkHitInfo_ecee50* info, UnkWeakTarget* other);
bool fn_7100ecebf4(UnkTileAttack_ecebf4* self, UnkTileGroupRef_ecebf4* group,
                   __attribute__((noescape)) const void* pos, __attribute__((noescape)) const void* dir,
                   UnkTileHitInfo_ecebf4* info, const void*, bool* found);
struct UnkImpactShot_lece7fc;
struct UnkImpactHit_lece7fc;
void fn_7100ece7fc(UnkImpactShot_lece7fc* self, const UnkImpactHit_lece7fc* hit, u32 arg);

// A kept point, copied as a pair and one.
struct __attribute__((packed, aligned(4))) UnkKeptPoint_lecd1a4 {
    u64 xy;
    u32 z;

    UnkKeptPoint_lecd1a4& operator=(const UnkKeptPoint_lecd1a4& other) {
        xy = other.xy;
        z = other.z;
        return *this;
    }
};

// ---- What is swept and hit --------------------------------------------------------------------------

struct UnkAttackOwner_lecd1a4 {
    u8 pad_0x0[0x1f0];
    void* movement;  // 0x1f0
    u8 pad_0x1f8[0x28];
    UnkAnimationComponent* animation;  // 0x220
};

struct UnkAttackOwnerRef_lecd1a4 {
    u8 pad_0x0[0x10];
    UnkAttackOwner_lecd1a4* target;  // 0x10
};

struct UnkAttack_lecd1a4 {
    u8 pad_0x0[0x8];
    u32 type;  // 0x8
    s32 field_0xc;
    u8 pad_0x10[0x10];
    u32 flags;  // 0x20
    u8 pad_0x24[0x18];
    UnkKeptPoint_lecd1a4 point;  // 0x3c
    u8 pad_0x48[0x28];
    UnkAttackOwnerRef_lecd1a4* owner;  // 0x70
    u8 pad_0x78[0x40];
    Vector3 direction;  // 0xb8
    u8 pad_0xc4[0xc];
    UnkKeptPoint_lecd1a4 last_point;      // 0xd0
    UnkKeptPoint_lecd1a4 previous_point;  // 0xdc

    UnkAttackOwner_lecd1a4* Owner() const { return owner ? owner->target : nullptr; }
    bool StopsByDefault() const { return !(flags & 0x1000) && (flags & 0x08001400) != 0x1400; }
};
static_assert(__builtin_offsetof(UnkAttack_lecd1a4, previous_point) == 0xdc, "layout");

struct UnkCollisionClass_lecd1a4 : ReflectedObject {
    u8 pad_0x8[0x81];
    bool field_0x89;
};
static_assert(__builtin_offsetof(UnkCollisionClass_lecd1a4, field_0x89) == 0x89, "layout");

struct UnkCollisionComponent_lecd1a4 : ReflectedObject {
    u8 pad_0x8[0x8];
    ReflectedObject* char_class;  // 0x10
    u8 pad_0x18[0x18];
    UnkHitActor_ecee50* actor;  // 0x30
};

struct UnkColliderShape_lecd1a4 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual s32 GetKind();
};

// The collision object a hit names.
struct UnkCollider_lecd1a4 {
    u8 pad_0x0[0x10];
    ReflectedObject* owner;  // 0x10
    u8 pad_0x18[0x140];
    UnkColliderShape_lecd1a4* shape;  // 0x158
};

// The player's shield: its box and whether the box is out of date.
struct UnkShield_lecd1a4 {
    void** vtable;
    u8 pad_0x8[0x38];
    f32 min_x;  // 0x40
    f32 min_y;
    f32 max_x;  // 0x48
    f32 max_y;
    u8 pad_0x50[0x10];
    bool dirty;  // 0x60

    void Refresh() { reinterpret_cast<void (*)(UnkShield_lecd1a4*)>(vtable[0x98 / 8])(this); }
};

// ---- The hits ---------------------------------------------------------------------------------------

// Takes a counted reference to a weak handle.
inline UnkRefPtr MakeRef_lecd1a4(WeakHandle* handle) {
    UnkRefPtr ref;
    if (handle)
        ++handle->ref_count;
    ref.ptr = handle;
    return ref;
}

struct UnkHit_lecd1a4 {
    UnkRefPtr object;
    UnkRefPtr field_0x8;
    s32 id;         // 0x10
    Vector3 point;  // 0x14
    Vector3 field_0x20;
    Vector3 normal;  // 0x2c
    f32 field_0x38;
    u32 flags;  // 0x3c
    u32 field_0x40;

    UnkHit_lecd1a4(const UnkRefPtr& object, const Vector3& point, const Vector3& normal, u32 flags)
        : object(object),
          id(-1),
          point(point),
          field_0x20(0.0f, 0.0f, 0.0f),
          normal(normal),
          field_0x38(0.0f),
          flags(flags),
          field_0x40(0) {}
    UnkHit_lecd1a4(const UnkHit_lecd1a4& other)
        : object(other.object),
          field_0x8(other.field_0x8),
          id(other.id),
          point(other.point),
          field_0x20(other.field_0x20),
          normal(other.normal),
          field_0x38(other.field_0x38),
          flags(other.flags),
          field_0x40(other.field_0x40) {}

    UnkCollider_lecd1a4* Collider() const {
        const WeakHandle* handle = static_cast<const WeakHandle*>(object.ptr);
        return handle ? reinterpret_cast<UnkCollider_lecd1a4*>(handle->target) : nullptr;
    }
    u32 Strength() const { return (flags & 0x40) ? field_0x40 : 0; }
};
static_assert(sizeof(UnkHit_lecd1a4) == 0x48, "layout");

static inline void ReleaseRef_lecd1a4(UnkRefObject* p) {
    if (p && --p->ref_count == 0)
        p->vf_0x10();
}

#pragma pack(push, 4)
// The hits of one query (vtable g_unk_7101a70eb0).
struct UnkHitList_lecd1a4 {
    void** vtable;
    u32 count;
    u8 storage[32 * sizeof(UnkHit_lecd1a4)];  // 0xc

    UnkHitList_lecd1a4() : count(0) {}
    ~UnkHitList_lecd1a4() {
        vtable = g_unk_7101a70eb0 + 2;
        for (u64 i = 0; i < count; i++) {
            ReleaseRef_lecd1a4(begin()[i].field_0x8.ptr);
            ReleaseRef_lecd1a4(begin()[i].object.ptr);
        }
        count = 0;
    }

    UnkHit_lecd1a4* begin() { return reinterpret_cast<UnkHit_lecd1a4*>(storage); }
    UnkHit_lecd1a4* end() { return begin() + count; }

    // Builds a hit in place when there is room: 1 added, 2 full, 3 added and now full.
    template <class... Args>
    UnkVisitResult_b0040 Add(const Args&... args) {
        s32 free = 32 - count;
        if (free <= 0) {
            if (count < 32)
                __builtin_unreachable();
            return UnkVisitResult_b0040(2);
        }
        new (&begin()[count]) UnkHit_lecd1a4(args...);
        ++count;
        return UnkVisitResult_b0040(free == 1 ? 3 : 1);
    }
};

// The point the hits are sorted by distance from, as the sort takes it: by value.
struct UnkHitOrder_lecd1a4 {
    f32 x;
    f32 y;
    f32 z;
};

// The hits, kept nearest first to a point (vtable g_unk_7101a96350).
struct UnkSortedHits_lecd1a4 : UnkHitList_lecd1a4 {
    UnkHitOrder_lecd1a4 origin;  // 0x90c

    explicit UnkSortedHits_lecd1a4(const Vector3& from) {
        vtable = g_unk_7101a96350 + 2;
        origin = {from.x, from.y, from.z};
    }

    static void SortBy(UnkHit_lecd1a4* first, UnkHit_lecd1a4* last, UnkHitOrder_lecd1a4 order) {
        fn_7100abbd40(reinterpret_cast<UnkEntry_7100abbd40*>(first), reinterpret_cast<UnkEntry_7100abbd40*>(last),
                      reinterpret_cast<UnkCmp_7100abbd40&>(order));
    }
    void AddSorted(const UnkRefPtr& object, const Vector3& point, const Vector3& direction) {
        Add(object, point, -direction, 0x18u);
        Sort();
    }
    void Sort() {
        UnkHitOrder_lecd1a4 order = origin;
        SortBy(begin(), end(), order);
    }
};
#pragma pack(pop)
static_assert(__builtin_offsetof(UnkSortedHits_lecd1a4, origin) == 0x90c, "layout");

// A segment in the plane, with the vector between its ends.
struct UnkSegment_lecd1a4 {
    CVector2D a;
    CVector2D b;
    CVector2D delta;

    UnkSegment_lecd1a4(f32 ax, f32 ay, f32 bx, f32 by) {
        a.x = ax;
        a.y = ay;
        b.x = bx;
        b.y = by;
        delta.x = bx - ax;
        delta.y = by - ay;
    }
};

inline Vector3 TranslationOf_lecd1a4(const Matrix44& m) { return Vector3(m.m[3], m.m[7], m.m[11]); }

// The identity moved to `t`.
static inline Matrix44 Translation(const Vector3& t) {
    f32 x = t.x;
    f32 y = t.y;
    f32 z = t.z;
    Matrix44 r = {};
    r.m[5] = 1.0f;
    r.m[10] = 1.0f;
    r.m[15] = 1.0f;
    r.m[0] = 1.0f;
    r.m[3] = x;
    r.m[7] = y;
    r.m[11] = z;
    return r;
}

template <const CClass* (*GetClass)()>
static inline bool IsKind(const ReflectedObject* object) {
    return fn_710009d50c(object->refl_GetDynamicClass(), GetClass());
}

static inline void StepBack_lecd1a4(Vector3& point, const Vector3& centre, const Vector3& from, f32 radius) {
    const Vector3 away = Normalized(centre - from);
    const f32 distance = radius + 25.0f;
    const f32 x = away.x * distance;
    const f32 y = away.y * distance;
    const f32 z = away.z * distance;
    point = centre - Vector3(x, y, z);
}

static inline void Halfway_lecd1a4(Vector3& point, const Vector3& from, const Vector3& delta) {
    point = delta * 0.5f + from;
}

static inline bool IsBehind_lecd1a4(const Vector3& centre, const Vector3& to, const Vector3& direction) {
    return Dot(centre - to, direction) < 0.0f;
}

// CLEANUP(steering): __builtin_unreachable: in Add, keeps the block of a full list between the room test and the add
// CLEANUP(steering): noescape on the vectors given to fn_7100ecee50 and fn_7100ecebf4: keeps `from` and `delta` in
// registers across the calls (goes once those two are in this file, which shows the compiler the same)
// NON_MATCHING(minor): the matrix before the circle shape is filled in another order (its zero fill, two of the
// subtractions and the ones)
bool fn_7100ecd1a4(UnkAttack_lecd1a4* self, const Vector3* start, const Vector3* end) {
    Vector3 from = *start;
    Vector3 to = *end;
    Vector3 delta = to - from;
    Vector3 dir = Normalized(delta);
    UnkSortedHits_lecd1a4 hits(from);

    UnkShield_lecd1a4* shield = static_cast<UnkShield_lecd1a4*>(fn_7100ed77a0(g_unk_71726af0b0));
    bool explodes = false;
    if (UnkAttackOwner_lecd1a4* owner = self->Owner()) {
        if (UnkAnimationComponent* animation = owner->animation)
            explodes = fn_710117b348(animation, CCharClassAutoexplodeProjectile3DTrack::refl_GetClass());
    }

    bool any = false;
    if (!shield && !explodes) {
        if (UnkTree* tree = static_cast<UnkTree*>(g_unk_7101d47310->field_0x608->field_0x820)) {
            UnkSegment_lecd1a4 segment(from.x, from.y, delta.x + to.x, delta.y + to.y);
            any = fn_7100d5c518(tree, g_unk_710164beac[self->type] | 0x80400,
                                reinterpret_cast<const UnkBox*>(&segment), &hits, 0);
            f32 radius = self->type == 4 ? 5.0f : (self->field_0xc == 1 ? 30.0f : 10.0f);
            Matrix44 xf = Translation(from - dir * radius);
            UnkLavaDropsShape_A2_b71 shape(&g_unk_710164779c, radius);
            bool touches = QueryCollisionTreeForTransformedShapeOverlaps(
                tree, 0x1080, reinterpret_cast<UnkShape*>(&shape), reinterpret_cast<const UnkMtx44*>(&xf), &hits, 0);
            any |= touches;
            if (!touches) {
                if (self->type == 4) {
                    any |= fn_7100d5c518(tree, 0x1080, reinterpret_cast<const UnkBox*>(&segment), &hits, 0);
                } else {
                    CVector2D flat;
                    Vector3 path = delta + delta;
                    fn_710007b430(&flat, reinterpret_cast<const CVector3D*>(&path));
                    any |= SweepShapeAgainstCollisionTree(tree, 0x1080, reinterpret_cast<UnkShape*>(&shape),
                                                          reinterpret_cast<const UnkMtx44*>(&xf),
                                                          reinterpret_cast<const Vec2*>(&flat), &hits, true);
                }
            }
        }
    } else {
        if (shield->dirty)
            shield->Refresh();
        f32 width = shield->max_x - shield->min_x;
        Matrix44 m = fn_7100d36a2c(reinterpret_cast<UnkShape*>(shield));
        Vector3 centre = TranslationOf_lecd1a4(m);
        f32 radius = width * 0.5f;
        f32 limit = radius * radius;
        UnkRefPtr object = MakeRef_lecd1a4(GetWeakHandle(reinterpret_cast<UnkWeakTarget*>(shield)));
        Vector3 direction(self->direction.x, self->direction.y, self->direction.z);
        Vector3 point = from;
        any = true;
        if (explodes) {
            StepBack_lecd1a4(point, centre, from, radius);
        } else if (!(DistanceSq(from, centre) <= limit)) {
            if (DistanceSq(to, centre) <= limit)
                point = to;
            else if (IsBehind_lecd1a4(centre, to, direction))
                Halfway_lecd1a4(point, from, delta);
            else
                any = false;
        }
        if (any)
            hits.AddSorted(object, point, direction);
    }
    bool stop = false;
    if (any) {
        for (UnkHit_lecd1a4* it = hits.begin(); it != hits.end(); ++it) {
            {
                UnkHit_lecd1a4 hit(*it);
                if (UnkCollider_lecd1a4* collider = it->Collider()) {
                    if (collider->shape->GetKind() == 0x10)
                        hit.point.z = start->z;
                }
                UnkCollider_lecd1a4* collider = it->Collider();
                ReflectedObject* object = collider ? collider->owner : nullptr;
                if (object) {
                    if (IsKind<fn_710085fc44>(object)) {
                        UnkCollisionComponent_lecd1a4* component =
                            static_cast<UnkCollisionComponent_lecd1a4*>(object);
                        ReflectedObject* char_class = component->char_class;
                        UnkCollisionClass_lecd1a4* collision_class =
                            IsKind<fn_710079a218>(char_class) ? static_cast<UnkCollisionClass_lecd1a4*>(char_class)
                                                              : nullptr;
                        if (!collision_class->field_0x89 || it->field_0x38 < 0.5f) {
                            s32 result = fn_7100ecee50(reinterpret_cast<UnkHitAttack_ecee50*>(self), component->actor,
                                                       reinterpret_cast<const u32*>(&from),
                                                       reinterpret_cast<const u32*>(&delta),
                                                       reinterpret_cast<UnkHitInfo_ecee50*>(&hit),
                                                       reinterpret_cast<UnkWeakTarget*>(collider));
                            if (result == 0) {
                                self->previous_point = self->last_point;
                                self->last_point = self->point;
                            }
                            stop = result == 0;
                        }
                    } else if (IsKind<fn_7100ca0484>(object)) {
                        bool found;
                        stop = fn_7100ecebf4(reinterpret_cast<UnkTileAttack_ecebf4*>(self),
                                             reinterpret_cast<UnkTileGroupRef_ecebf4*>(object), &from, &delta,
                                             reinterpret_cast<UnkTileHitInfo_ecebf4*>(&hit), nullptr, &found);
                        if (!found)
                            fn_7100ece7fc(reinterpret_cast<UnkImpactShot_lece7fc*>(self),
                                          reinterpret_cast<const UnkImpactHit_lece7fc*>(&hit), 1);
                    } else {
                        bool trigger = IsKind<CBaseTriggerComponent::refl_GetClass>(object);
                        bool scenario = IsKind<fn_710119ea84>(object);
                        if (trigger || scenario) {
                            UnkAttackOwner_lecd1a4* owner = self->Owner();
                            if (!(owner && owner->movement && Dot(dir, hit.normal) > 0.9f)) {
                                stop = self->StopsByDefault();
                                fn_7100ece7fc(reinterpret_cast<UnkImpactShot_lece7fc*>(self),
                                              reinterpret_cast<const UnkImpactHit_lece7fc*>(&hit), hit.Strength());
                            }
                        }
                    }
                }
            }
            if (stop)
                break;
        }
    }
    return stop;
}
