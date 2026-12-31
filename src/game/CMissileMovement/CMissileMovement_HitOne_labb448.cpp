// build-flags: debug-info
// CMissileMovement unit (tools/tu_map.py unit 1618): checks a step of the missile, from `from` to `to`, against the
// one collider that fn_7100ed77a0 gives, as a sphere, and hands the hit to the hit check (fn_7100ac5b8c). With no
// such collider the step goes to fn_7100ac4fcc.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CStrId.h"
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "game/CAbilityEnergyWave.h"
#include "game/CDroppableComponent.h"
#include "game/CMeleeComponent.h"
#include "game/CShotManager/CTunableShotManager.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkVec3fOps.h"
#include "game/logic/collision/CCollider.h"
#include "game_s2/WeakHandle.h"
#include "reflected/CCharClassAutoexplodeProjectile3DTrack.h"
#include "types.h"

using base::math::Matrix44;
using base::math::Vector3;

extern void* g_unk_7101a96350[];

struct UnkCastMovement_lac4fcc;
struct UnkCmp_7100abbd40;
struct UnkEntry_7100abbd40;
struct UnkLockOnMissileMovement_lab73c0;
struct UnkSortedHits_lac4fcc;

// A counted reference to a weak handle, handed over by value.
struct UnkWeakRef_lab73c0 {
    WeakHandle* handle;

    explicit UnkWeakRef_lab73c0(WeakHandle* p) : handle(nullptr) {
        if (p) {
            ++p->ref_count;
            handle = p;
        }
    }
    ~UnkWeakRef_lab73c0() {
        WeakHandle* p = handle;
        if (p && --p->ref_count == 0)
            p->vf_0x10();
    }
};

// A counted reference to a collider's weak handle, handed over by value.
struct UnkColliderRef_lac4fcc {
    WeakHandle* handle;

    UnkColliderRef_lac4fcc(const UnkColliderRef_lac4fcc& other);
    ~UnkColliderRef_lac4fcc();
};

inline UnkColliderRef_lac4fcc::UnkColliderRef_lac4fcc(const UnkColliderRef_lac4fcc& other) : handle(nullptr) {
    if (WeakHandle* p = other.handle) {
        ++p->ref_count;
        handle = p;
    }
}

inline UnkColliderRef_lac4fcc::~UnkColliderRef_lac4fcc() {
    WeakHandle* p = handle;
    if (p && --p->ref_count == 0)
        p->vf_0x10();
}

bool fn_7100ac4fcc(UnkCastMovement_lac4fcc* self, const Vector3* from, const Vector3* to, bool check_before_cast,
                   bool check_collision, UnkColliderRef_lac4fcc collider);
bool fn_7100ac5b8c(UnkCastMovement_lac4fcc* self, UnkSortedHits_lac4fcc* hits, bool overlap, const Vector3& dir,
                   const Vector3& from, const Vector3& delta);
void fn_7100abbd40(UnkEntry_7100abbd40*, UnkEntry_7100abbd40*, UnkCmp_7100abbd40&);

// The collider: a sphere as wide as its box is along x.
struct UnkSphereCollider_labb448 : UnkWeakTarget {
    virtual void vf_0x30();
    virtual void vf_0x38();
    virtual void vf_0x40();
    virtual void vf_0x48();
    virtual void vf_0x50();
    virtual void vf_0x58();
    virtual void vf_0x60();
    virtual void vf_0x68();
    virtual void vf_0x70();
    virtual void vf_0x78();
    virtual void vf_0x80();
    virtual void vf_0x88();
    virtual void vf_0x90();
    virtual void vf_0x98();

    u8 pad_0x8[0x38];
    Vector3 min_corner;  // 0x40
    u8 pad_0x4c[0x14];
    bool field_0x60;

    f32 Top() const { return reinterpret_cast<const f32*>(&min_corner)[2]; }
};

struct UnkHitActor_labb448 {
    u8 pad_0x0[0x220];
    UnkAnimationComponent* animation;  // 0x220
};

struct UnkHitActorHandle_labb448 {
    u8 pad_0x0[0x10];
    UnkHitActor_labb448* actor;  // 0x10
};

struct UnkMissileDef_labb448 {
    u8 pad_0x0[0x108];
    base::global::CStrId collision_collider;  // 0x108
};

struct UnkMissileMovement_labb448 {
    u8 pad_0x0[0x40];
    Vector3 dir;  // 0x40
    u8 pad_0x4c[0x230 - 0x4c];
    UnkHitActorHandle_labb448* target;  // 0x230
    u8 pad_0x238[0x4a8 - 0x238];
    WeakHandle* collision_collider;  // 0x4a8
    u8 pad_0x4b0[0x5f0 - 0x4b0];
    UnkMissileDef_labb448* def;  // 0x5f0
};
static_assert(__builtin_offsetof(UnkMissileMovement_labb448, def) == 0x5f0, "layout");

// A counted reference kept in a hit.
struct UnkHitRef_labb448 {
    WeakHandle* handle;

    explicit UnkHitRef_labb448(WeakHandle* p) : handle(nullptr) { AssignRef(&handle, p); }
    ~UnkHitRef_labb448() {
        WeakHandle* p = handle;
        if (p && --p->ref_count == 0)
            p->vf_0x10();
    }
};

#pragma pack(push, 4)
struct UnkHit_labb448 {
    UnkHitRef_labb448 object;  // 0x0
    UnkHitRef_labb448 source;  // 0x8
    s32 part;                  // 0x10
    Vector3 pos;               // 0x14
    Vector3 field_0x20;
    Vector3 normal;  // 0x2c
    u32 field_0x38;
    u32 field_0x3c;
    u32 field_0x40;
    u32 field_0x44;

    UnkHit_labb448(WeakHandle* object_, const Vector3& pos_, const Vector3& normal_)
        : object(object_), source(nullptr), part(-1), pos(pos_), field_0x20(0.0f, 0.0f, 0.0f), normal(normal_),
          field_0x38(0), field_0x3c(0x18), field_0x40(0) {}
};
static_assert(sizeof(UnkHit_labb448) == 0x48, "layout");

// std::sort, with the point the hits are ordered by their distance from as the comparator.
inline void Sort_labb448(UnkHit_labb448* first, UnkHit_labb448* last, Vector3 origin) {
    fn_7100abbd40(reinterpret_cast<UnkEntry_7100abbd40*>(first), reinterpret_cast<UnkEntry_7100abbd40*>(last),
                  reinterpret_cast<UnkCmp_7100abbd40&>(origin));
}

// Up to 32 hits.
struct UnkHitList_labb448 {
    void** vtable;
    u32 count;
    u8 storage[32 * sizeof(UnkHit_labb448)];  // 0xc

    UnkHitList_labb448() : vtable(g_unk_7101a70eb0 + 2), count(0) {}
    ~UnkHitList_labb448() {
        vtable = g_unk_7101a70eb0 + 2;
        for (u32 i = 0; i < count; ++i)
            begin()[i].~UnkHit_labb448();
    }

    UnkHit_labb448* begin() { return reinterpret_cast<UnkHit_labb448*>(storage); }
    UnkHit_labb448* end() { return begin() + count; }
};

// The same, kept nearest first to a point.
struct UnkSortedHits_labb448 : UnkHitList_labb448 {
    Vector3 origin;  // 0x90c

    void Sort() { Sort_labb448(begin(), end(), origin); }

    explicit UnkSortedHits_labb448(const Vector3& from) {
        vtable = g_unk_7101a96350 + 2;
        origin = from;
    }
};
#pragma pack(pop)
static_assert(__builtin_offsetof(UnkSortedHits_labb448, origin) == 0x90c, "layout");

inline base::math::CVector3D Normal_labb448(const Vector3& v) {
    const f32 inverse = InvLengthEps(v);
    return {v.x * inverse, v.y * inverse, v.z * inverse};
}

inline Vector3 Scaled_labb448(const base::math::CVector3D& v, f32 s) {
    const f32 x = v.x * s;
    const f32 y = v.y * s;
    const f32 z = v.z * s;
    return Vector3(x, y, z);
}

static inline bool PickPoint_labb448(UnkMissileMovement_labb448* self, const Vector3& from, const Vector3& to, const Vector3& center, f32 radius, f32 radius_sq, Vector3& at) {
    if (DistanceSq(from, center) <= radius_sq) {
        at = Vector3(from.x, from.y, from.z);
    } else if (DistanceSq(to, center) <= radius_sq) {
        at = to;
    } else if (Dot(center - to, self->dir) < 0.0f) {
        at = from + (to - from) * 0.5f;
    } else {
        UnkHitActor_labb448* actor = self->target ? self->target->actor : nullptr;
        if (!actor || !actor->animation ||
            !fn_710117b348(actor->animation, CCharClassAutoexplodeProjectile3DTrack::refl_GetClass()))
            return false;
        at = center - Scaled_labb448(Normal_labb448(center - from), radius + 25.0f);
    }

    return true;
}

static inline UnkWeakTarget* TargetOf(const WeakHandle* handle) {
    return handle ? handle->target : nullptr;
}

// The weak handle of `target`, or null.
static inline WeakHandle* HandleOf(UnkWeakTarget* target) {
    return target ? GetWeakHandle(target) : nullptr;
}

bool fn_7100abb448(UnkLockOnMissileMovement_lab73c0* movement, void* other, void* contact, bool flag, bool check,
                   UnkWeakRef_lab73c0 collider) {
    UnkMissileMovement_labb448* self = reinterpret_cast<UnkMissileMovement_labb448*>(movement);
    UnkCastMovement_lac4fcc* caster = reinterpret_cast<UnkCastMovement_lac4fcc*>(movement);
    const Vector3* from_ptr = static_cast<const Vector3*>(other);
    const Vector3* to_ptr = static_cast<const Vector3*>(contact);

    UnkSphereCollider_labb448* sphere = static_cast<UnkSphereCollider_labb448*>(fn_7100ed77a0(g_unk_71726af0b0));
    if (sphere) {
        const Vector3 from = *from_ptr;
        const Vector3 to = *to_ptr;
        const Vector3 delta = to - from;
        const Vector3 dir = Normalized(delta);
        if (sphere->field_0x60)
            sphere->vf_0x98();
        const f32 radius = (sphere->Top() - sphere->min_corner.x) * 0.5f;
        const f32 radius_sq = radius * radius;
        const Matrix44 transform = fn_7100d36a2c(reinterpret_cast<UnkShape*>(sphere));
        const Vector3 center(transform.m[3], transform.m[7], transform.m[11]);
        UnkWeakRef_lab73c0 handle(HandleOf(sphere));

        const Vector3 normal = -self->dir;
        Vector3 at;
        const bool hit = PickPoint_labb448(self, from, to, center, radius, radius_sq, at);
        if (!hit)
            return false;

        UnkSortedHits_labb448 hits(from);
        new (&hits.begin()[hits.count]) UnkHit_labb448(handle.handle, at, normal);
        ++hits.count;
        hits.Sort();

        UnkWeakTarget* source = nullptr;
        if (check) {
            bool own = self->def->collision_collider.data != &g_string_pool->empty && TargetOf(self->collision_collider);
            if (own || TargetOf(collider.handle)) {
                WeakHandle** ref = TargetOf(collider.handle) ? &collider.handle : &self->collision_collider;
                source = TargetOf(*ref);
            }
        }
        for (UnkHit_labb448& hit : hits)
            fn_710092f0b4(reinterpret_cast<UnkWeakTargetSlot_A5_b63*>(&hit), source);
        return fn_7100ac5b8c(caster, reinterpret_cast<UnkSortedHits_lac4fcc*>(&hits), true, dir, from, delta);
    }
    return fn_7100ac4fcc(caster, from_ptr, to_ptr, flag, check,
                         reinterpret_cast<const UnkColliderRef_lac4fcc&>(collider));
}
