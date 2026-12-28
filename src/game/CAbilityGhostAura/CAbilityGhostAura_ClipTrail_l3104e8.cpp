// CAbilityGhostAura unit: sweeps the player's capsule along the recorded trail, stretch by stretch, and cuts the
// trail short where an actor or the level is in the way; then writes the trail's length and how much of the way
// asked for it covers. One recorded position, with the distance walked when it was recorded.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>
#include <new>

#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/math/CVectorOps.h"
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "base/reflection/UnkReflStatics.h"
#include "game/CAbilityGhostAura.h"
#include "game/CCollisionComponent.h"
#include "game/CLifeComponent.h"
#include "game/UnkCollisionShape.h"
#include "game/UnkGameManager.h"
#include "game/UnkManager_71726af468.h"
#include "game/UnkTU108.h"
#include "game/UnkTU2509.h"
#include "game/UnkTU2510.h"
#include "game/UnkTU365.h"
#include "game/UnkTileOutline.h"
#include "game/UnkVec3fOps.h"
#include "game/UnkXformNode.h"
#include "game/logic/collision/CAABoxShape2D.h"
#include "game/logic/collision/CCapsuleShape2D.h"
#include "game/logic/collision/CPolygonCollectionShape.h"
#include "game/logic/collision/UnkColliderResult.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

extern void* g_unk_7101a22d68[];
extern __attribute__((visibility("hidden"))) base::global::CStrId g_unk_71726af4b8;

struct UnkRefl_fn_710030d850;
template <>
base::reflection::ReflectedObject* base::reflection::refl_FindTyped<UnkRefl_fn_710030d850>(void*);

// A counted reference held by a hit.
struct UnkHitRef_l30d464 {
    UnkRefObject* ptr;

    UnkHitRef_l30d464() : ptr(nullptr) {}
    ~UnkHitRef_l30d464() {
        if (UnkRefObject* p = ptr) {
            if (--p->ref_count == 0)
                p->vf_0x10();
        }
    }
};

struct UnkCollisionHit_l30d464 {
    UnkHitRef_l30d464 object;
    UnkHitRef_l30d464 field_0x8;
    s32 id;
    base::math::Vector3 point;
    base::math::Vector3 field_0x20;
    base::math::Vector3 normal;
    u32 field_0x38;
    u32 flags;
    u32 field_0x40;

    UnkCollisionHit_l30d464()
        : id(-1), point(0.0f, 0.0f, 0.0f), field_0x20(0.0f, 0.0f, 0.0f), normal(0.0f, 0.0f, 0.0f), field_0x38(0),
          flags(0), field_0x40(0) {}
};

struct UnkRay_l30d464 {
    bool field_0x0;
    u8 pad_0x1[0x7];
    base::math::Vector3 origin;       // 0x8
    const base::math::Vector3* dir;   // 0x18
    u32 mask;              // 0x20

    UnkRay_l30d464(const base::math::Vector3& o, const base::math::Vector3* d) : field_0x0(false), origin(o), dir(d), mask(0x20000000) {}
};

// A query's nearest hit and the ray it was cast along.
struct UnkHitQuery_l30d464 {
    void** vtable;
    UnkCollisionHit_l30d464 hit;  // 0x8
    UnkRay_l30d464 ray;           // 0x50

    UnkHitQuery_l30d464(const base::math::Vector3& from, const base::math::Vector3* dir, void** vtable)
        : ray(from, dir) {
        this->vtable = vtable;
    }
    ~UnkHitQuery_l30d464() { vtable = g_unk_7101a20ed8 + 2; }
};

// The query with the vtable g_unk_7101a22d68, which keeps the ray twice.
struct UnkRayQuery_l30d464 : UnkHitQuery_l30d464 {
    UnkRay_l30d464 field_0x78;

    UnkRayQuery_l30d464(base::math::Vector3 from, const base::math::Vector3* dir)
        : UnkHitQuery_l30d464(from, dir, g_unk_7101a22d68 + 2), field_0x78(from, dir) {}
};
static_assert(sizeof(UnkRayQuery_l30d464) == 0xa0, "query");

struct UnkHitComponent_l30d464 : base::reflection::ReflectedObject {
    u8 pad_0x8[0x28];
    void* entity;  // 0x30
};

// What a hit's handle points at.
struct UnkHitTarget_l30d464 {
    void** vtable;
    u8 pad_0x8[0x8];
    UnkHitComponent_l30d464* component;  // 0x10
    u8 pad_0x18[0x8];
    base::global::CStrId field_0x20;
    u8 pad_0x28[0x18];
    f32 field_0x40;
    u8 pad_0x44[0x4];
    f32 field_0x48;
    u8 pad_0x4c[0x14];
    bool field_0x60;

    u32 vf_0x58() { return reinterpret_cast<u32 (*)(UnkHitTarget_l30d464*)>(vtable[0x58 / 8])(this); }
    void vf_0x98() { reinterpret_cast<void (*)(UnkHitTarget_l30d464*)>(vtable[0x98 / 8])(this); }
};
static_assert(__builtin_offsetof(UnkHitTarget_l30d464, field_0x60) == 0x60, "target");

struct UnkHitHandle_l30d464 : UnkRefObject {
    UnkHitTarget_l30d464* target;  // 0x10
};

static inline f32 ClampCosine(f32 v, f32 lo, f32 hi) {
    v = !(v >= hi) ? v : hi;
    return !(v < lo) ? v : lo;
}

static inline bool IsNearer_l30d464(u32 flags, f32 along, f32 distance) {
    return (flags & 0x10) && along < distance;
}

// Shortens `*distance` to what the level or an object puts in the shape's way along the direction.
bool fn_710030d464(void* self, UnkShape* shape, const base::math::Vector3* from, const base::math::Vector3* dir,
                   f32* distance) {
    UnkGameManagerSub_0x608* sub = g_unk_7101d47310->field_0x608;
    UnkTree* tree = sub ? static_cast<UnkTree*>(sub->field_0x820) : nullptr;
    base::math::Vector3 back = -*dir;
    UnkRayQuery_l30d464 query(*from, &back);
    const UnkMtx44* identity = reinterpret_cast<const UnkMtx44*>(&g_unk_7101a1a680);
    if (!QueryCollisionTreeForTransformedShapeOverlaps(tree, 0x409, shape, identity, &query, 0) &&
        !QueryCollisionTreeForTransformedShapeOverlaps(tree, 0x10000, shape, identity, &query, 1))
        return false;

    base::math::Vector3 delta = query.hit.point - *from;
    base::math::Vector3 forward = Normalized(*dir);
    base::math::Vector3 toward = Normalized(delta);
    f32 angle = acosf(ClampCosine(Dot(forward, toward), -1.0f, 1.0f));
    f32 length = Length(delta);
    f32 cosine = cosf(angle);
    if (!(query.hit.flags & 0x20))
        return false;
    f32 along = length * cosine;
    if (IsNearer_l30d464(query.hit.flags, along, *distance)) {
        UnkHitHandle_l30d464* handle = static_cast<UnkHitHandle_l30d464*>(query.hit.object.ptr);
        UnkHitTarget_l30d464* target = handle ? handle->target : nullptr;
        if (target && target->component) {
            UnkHitComponent_l30d464* component = target->component;
            if (fn_710009d50c(component->refl_GetDynamicClass(), fn_7100ca0484())) {
                along += -100.0f;
            } else if ((target->vf_0x58() & 0x10000) || target->field_0x20 == g_unk_71726af4b8) {
                if (!fn_710009d50c(component->refl_GetDynamicClass(), fn_71010c23d0()) || !component->entity)
                    return false;
                if (!base::reflection::refl_FindTyped<UnkRefl_fn_710030d850>(component->entity))
                    return false;
                if (target->field_0x60)
                    target->vf_0x98();
                f32 half = (target->field_0x48 - target->field_0x40) * 0.5f;
                along += half + half + 200.0f;
                *distance = along;
            }
        }
        *distance = along;
        return true;
    }
    return false;
}

using base::math::Matrix44;
using base::math::Vector3;

extern void* g_unk_7101a22d90[];  // the ray contact's vtable

struct UnkMtx44;
struct UnkCollisionContainer_l864e34;
bool fn_7100864e34(UnkCollisionContainer_l864e34* self, u32 mask, UnkShape* shape, const UnkMtx44* xf, void* filter,
                   u32 flags);

// The bounds of the actor's collision, returned in memory.
struct UnkSonarBounds_la0fbd8 {
    f32 min_x, min_y;
    f32 max_x, max_y;

    UnkSonarBounds_la0fbd8(const UnkSonarBounds_la0fbd8& o)
        : min_x(o.min_x), min_y(o.min_y), max_x(o.max_x), max_y(o.max_y) {}
};

struct UnkCastHitRef_l30d92c {
    WeakHandle* ptr;

    UnkCastHitRef_l30d92c() : ptr(nullptr) {}
    ~UnkCastHitRef_l30d92c() {
        if (WeakHandle* p = ptr) {
            if (--p->ref_count == 0)
                p->vf_0x10();
        }
    }
};

struct UnkCastHit_l30d92c {
    UnkCastHitRef_l30d92c object;
    UnkCastHitRef_l30d92c field_0x8;
    s32 id;
    Vector3 point;
    Vector3 field_0x20;
    Vector3 normal;
    u32 field_0x38;
    u32 flags;
    u32 field_0x40;

    UnkCastHit_l30d92c()
        : id(-1), point(0.0f, 0.0f, 0.0f), field_0x20(0.0f, 0.0f, 0.0f), normal(0.0f, 0.0f, 0.0f), field_0x38(0),
          flags(0), field_0x40(0) {}
};

struct UnkCastRay_l30d92c {
    bool hit;
    u8 pad_0x1[7];
    Vector3 origin;      // 0x8
    const Vector3* dir;  // 0x18
    u32 mask;            // 0x20

    UnkCastRay_l30d92c(const Vector3& o, const Vector3* d) : hit(false), origin(o), dir(d), mask(0x20000000) {}
};

// A query's nearest hit along a ray; the vtable is the derived query's.
struct UnkCastRayHit_l30d92c {
    void** vtable;
    UnkCastHit_l30d92c hit;  // 0x8
    UnkCastRay_l30d92c ray;  // 0x50

    UnkCastRayHit_l30d92c(const Vector3& from, const Vector3* dir) : ray(from, dir) { vtable = g_unk_7101a22d68 + 2; }
    ~UnkCastRayHit_l30d92c() { vtable = g_unk_7101a20ed8 + 2; }
};

// The query, with a second copy of the ray.
struct UnkCastQuery_l30d92c : UnkCastRayHit_l30d92c {
    UnkCastRay_l30d92c field_0x78;

    UnkCastQuery_l30d92c(Vector3 from, const Vector3* dir) : UnkCastRayHit_l30d92c(from, dir), field_0x78(from, dir) {}
};

// The contact a shape test reports; the vtable is the ray contact's.
struct UnkCastContactPoint_l30d92c {
    void** vtable;
    s32 field_0x8;
    Vector3 point;  // 0xc
    Vector3 field_0x18;
    Vector3 field_0x24;
    u32 field_0x30;
    u32 field_0x34;

    UnkCastContactPoint_l30d92c()
        : field_0x8(-1), point(0.0f, 0.0f, 0.0f), field_0x18(0.0f, 0.0f, 0.0f), field_0x24(0.0f, 0.0f, 0.0f),
          field_0x30(0), field_0x34(0) {
        vtable = g_unk_7101a22d90 + 2;
    }
};

// The contact, tested against a ray.
struct UnkCastContact_l30d92c : UnkCastContactPoint_l30d92c {
    UnkCastRay_l30d92c ray;  // 0x38

    UnkCastContact_l30d92c(Vector3 from, const Vector3* dir) : ray(from, dir) {}
};

// A shape: its transform follows the vtable.
struct UnkCastShape_l30d92c {
    void* vtable;
    Matrix44 transform;
};

struct UnkCastBoxShape_l30d92c : UnkCastShape_l30d92c {
    u8 pad_0x48[0x78];

    explicit UnkCastBoxShape_l30d92c(const UnkSonarBounds_la0fbd8& bounds) {
        fn_7100d5e1f8(reinterpret_cast<UnkCollisionShape*>(this), reinterpret_cast<const UnkBox2D*>(&bounds));
    }
    ~UnkCastBoxShape_l30d92c() { fn_7100d5e2c8(reinterpret_cast<UnkCollisionShape*>(this)); }
};

struct UnkCastLife_l30d92c {
    u8 pad_0x0[0x70];
    s32 state;  // 2: dead
};

struct UnkCastActor_l30d92c {
    u8 pad_0x0[0x1b8];
    UnkCastLife_l30d92c* life;  // 0x1b8
    u8 pad_0x1c0[0x80];
    void* ai;  // 0x240
    u8 pad_0x248[0x58];
    void* collision;  // 0x2a0
};

struct UnkCastActorNode_l30d92c {
    UnkCastActor_l30d92c* actor;
    UnkCastActorNode_l30d92c* next;
};

// The manager's list of actors.
struct UnkCastManager_l30d92c {
    u8 pad_0x0[0x20];
    UnkCastActorNode_l30d92c* actors;  // 0x20
};

struct UnkCastLink_l30d92c {
    u8 pad_0x0[0x30];
    UnkCastActor_l30d92c* actor;
};

struct UnkCastAura_l30d92c {
    u8 pad_0x0[0xc0];
    UnkCastLink_l30d92c* link;
};

static inline UnkCastManager_l30d92c* ActorManager() {
    UnkManager_71726af468* manager = g_unk_71726af468;
    if (!manager) {
        manager = static_cast<UnkManager_71726af468*>(AllocateObject(0x2610, 0x3f));
        fn_7100da7e2c(manager);
        g_unk_71726af468 = manager;
    }
    return reinterpret_cast<UnkCastManager_l30d92c*>(manager);
}

static inline UnkShapeTester_A5_b68* Tester() {
    UnkShapeTester_A5_b68* tester = g_unk_71726a47a0;
    if (!tester) {
        tester = static_cast<UnkShapeTester_A5_b68*>(AllocateObject(8, 0x3f));
        fn_7100d5134c(tester);
        g_unk_71726a47a0 = tester;
    }
    return tester;
}

static inline UnkColliderResult TestShapes(UnkShapeTester_A5_b68* tester, UnkCastShape_l30d92c* shape,
                                           UnkCastShape_l30d92c* other, UnkCastContact_l30d92c* contact) {
    return fn_7100d51368(tester, shape, &shape->transform, other, other->transform,
                         reinterpret_cast<UnkShapeFilter_ovb0107*>(contact), 0);
}

static inline bool IsNearZero(f32 v) {
    return v - 1e-5f <= 0.0f && v + 1e-5f >= 0.0f;
}

// How far `delta` reaches along `dir`.
static inline f32 DistanceAlong(const Vector3& dir, const Vector3& delta) {
    f32 angle = acosf(ClampCosine(Dot(Normalized(dir), Normalized(delta)), -1.0f, 1.0f));
    return Length(delta) * cosf(angle);
}

// The same for the actors' collision.
bool fn_710030d92c(UnkCastAura_l30d92c* self, UnkCastShape_l30d92c* shape, const Vector3* from, const Vector3* dir,
                   f32* distance) {
    UnkCastLife_l30d92c* own_life = self->link->actor->life;
    if (own_life && fn_7101161088(own_life))
        return false;

    bool found = false;
    for (UnkCastActorNode_l30d92c* node = ActorManager()->actors; node; node = node->next) {
        const UnkCastActor_l30d92c* actor = node->actor;
        void* ai = actor->ai;
        UnkCastLife_l30d92c* life = actor->life;
        if (!life || !ai)
            continue;
        void* collision = actor->collision;
        if (life->state == 2 || !collision)
            continue;

        UnkCastContact_l30d92c contact(*from, nullptr);
        const UnkSonarBounds_la0fbd8 bounds = fn_71008653c0(collision, 0x100, 0x20000000);
        UnkCastBoxShape_l30d92c box(bounds);
        UnkColliderResult result = TestShapes(Tester(), shape, &box, &contact);
        if ((result.bits & 1) && contact.ray.hit) {
            UnkCastQuery_l30d92c query(*from, nullptr);
            if (fn_7100864e34(static_cast<UnkCollisionContainer_l864e34*>(collision), 0x100,
                              reinterpret_cast<UnkShape*>(shape), reinterpret_cast<const UnkMtx44*>(&shape->transform),
                              &query, 0)) {
                f32 along = DistanceAlong(*dir, query.hit.point - *from);
                const bool apart = !IsNearZero(along);
                const bool nearer = along < *distance;
                if (nearer & apart) {
                    *distance = along;
                    found = true;
                }
            }
        }
    }
    return found;
}

using base::math::CVector2D;
using base::math::CVector3D;
using base::math::Vector3;

struct UnkGhostAuraTrailPoint_l310164 {
    base::math::Vector3 pos;
    f32 walked;
    bool field_0x10;
    bool field_0x11;
};

using UnkGhostAuraTrail_l310164 = base::global::CRntVector<UnkGhostAuraTrailPoint_l310164>;

struct UnkGhostAuraEntry_b0040;

void fn_71003121b0(UnkSelf_710030c0c0* self, UnkGhostAuraTrail_l310164& trail, f32 walked);
void fn_7100314c88(base::global::CRntVector<UnkGhostAuraEntry_b0040>* self, u32 n);

constexpr f32 kFar_l3104e8 = 3.40282347e+38f;

struct UnkClipCapsule_l3104e8 {
    void* vtable;
    base::math::Matrix44 transform;  // 0x8
};

struct UnkClipLink_l3104e8 {
    u8 pad_0x0[0x30];
    void* actor;  // 0x30
};

struct UnkClipAura_l3104e8 {
    u8 pad_0x0[0xc0];
    UnkClipLink_l3104e8* link;  // 0xc0
    u8 pad_0xc8[0x490 - 0xc8];
    f32 half_width;  // 0x490
};

// The distances the dash keeps from an actor, by its side and whether the point is on the ground.
struct UnkClipTunables_l3104e8 {
    u8 pad_0x0[0x7c];
    f32 air_margin_2;     // 0x7c
    f32 air_margin_1;     // 0x80
    f32 ground_margin_2;  // 0x84
    f32 ground_margin_1;  // 0x88
};

static inline const UnkClipTunables_l3104e8& Tunables() {
    return reinterpret_cast<const UnkClipTunables_l3104e8&>(g_tunable_ability_ghost_aura);
}

// A polygon collection shape built from one outline.
struct UnkClipPolygon_l3104e8 {
    u8 pad_0x0[0x98];
    bool field_0x98;
    u8 pad_0x99[0x120 - 0x99];

    explicit UnkClipPolygon_l3104e8(UnkTileOutline* outline) {
        fn_7100d62b04(this);
        fn_7100d62d40(reinterpret_cast<UnkTileOutlines*>(this), outline);
        field_0x98 = true;
    }
    ~UnkClipPolygon_l3104e8() { fn_7100d62bd8(this); }
};
static_assert(sizeof(UnkClipPolygon_l3104e8) == 0x120, "layout");

// A point of the plane the game plays in, from one in space.
struct UnkClipFlat_l3104e8 : CVector2D {
    explicit UnkClipFlat_l3104e8(const CVector3D& v) { fn_710007b430(this, &v); }
};

static inline CVector3D InSpace(const Vector3& v) {
    return {v.x, v.y, v.z};
}

static inline void AddCorner(UnkTileOutline* outline, const CVector2D& corner) {
    Vector3 point(corner.x, corner.y, 0.0f);
    fn_7100118b94(outline, reinterpret_cast<UnkVec3_71003e6530*>(&point));
}

static inline u32 Count(const UnkGhostAuraTrail_l310164& trail) {
    return trail.count;
}

// The trail's element at `index`, growing the trail to hold it when it grows on access.
static inline UnkGhostAuraTrailPoint_l310164& At(UnkGhostAuraTrail_l310164& trail, u32 index) {
    if (trail.grow_on_access && index >= trail.count) {
        u32 cap = trail.capacity;
        if (cap <= index && trail.step != 0) {
            u32 new_capacity = trail.GrownCapacity(index);
            if (cap < new_capacity) {
                auto* p = static_cast<UnkGhostAuraTrailPoint_l310164*>(trail.allocator->Allocate(
                    (u64)new_capacity * sizeof(UnkGhostAuraTrailPoint_l310164), 8, trail.flags));
                if (trail.data) {
                    UnkGhostAuraTrailPoint_l310164* src = trail.data;
                    UnkGhostAuraTrailPoint_l310164* dst = p;
                    for (u32 i = 0; i < trail.count; ++i, ++dst, ++src)
                        new (dst) UnkGhostAuraTrailPoint_l310164(*src);
                    trail.allocator->Free(trail.data);
                }
                trail.data = p;
                trail.capacity = new_capacity;
            }
        }
        fn_7100314c88(reinterpret_cast<base::global::CRntVector<UnkGhostAuraEntry_b0040>*>(&trail), index + 1);
    }
    return trail.data[index];
}

static inline f32 Clamp01(f32 v) {
    return v <= 0.0f ? 0.0f : !(v >= 1.0f) ? v : 1.0f;
}

// How far the dash stops before an actor.
static inline f32 ActorMargin(const UnkClipAura_l3104e8* self, u32 side, bool on_ground) {
    if (self->link && self->link->actor) {
        if (side == 1) {
            if (on_ground)
                return Tunables().ground_margin_1;
            return Tunables().air_margin_1;
        }
        if (side == 2) {
            if (on_ground)
                return Tunables().ground_margin_2;
            return Tunables().air_margin_2;
        }
    }
    return 0.0f;
}

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_71003104e8(UnkSelf_710030c0c0* aura, void* capsule_shape, u32 side, void* a3, void* length_out,
                   base::global::CRntVector<UnkGhostAuraTrailPoint_l310164>& trail, u32* fraction_out) {
    auto* self = reinterpret_cast<UnkClipAura_l3104e8*>(aura);
    f32* length = static_cast<f32*>(length_out);
    f32* fraction = reinterpret_cast<f32*>(fraction_out);
    if (trail.count <= 1) {
        trail.count = 0;
        *length = 0.0f;
        return;
    }

    const f32 wanted = trail.data[trail.count - 1].walked * Clamp01(*fraction);
    fn_71003121b0(aura, trail, wanted);
    auto* capsule = static_cast<UnkClipCapsule_l3104e8*>(capsule_shape);
    const Vector3 offset(capsule->transform.m[3], capsule->transform.m[7], capsule->transform.m[11]);
    const f32 half_height = fn_7100d60238(capsule);
    const f32 radius = fn_7100d60230(capsule);

    const CVector2D up = CVector2D{0.0f, 1.0f} * (half_height + radius + 0.1f);

    Vector3 prev = At(trail, 0).pos;
    UnkGhostAuraTrailPoint_l310164* prev_point = &At(trail, 0);
    bool clear = true;
    for (u32 i = 1; i < Count(trail); ++i) {
        UnkGhostAuraTrailPoint_l310164& cur = trail.data[i];
        const Vector3 pos = cur.pos;
        const bool is_last = i == Count(trail) - 1;
        const Vector3 delta = pos - prev;
        Vector3 dir = Normalized(delta);
        const f32 stretch = Length(delta);
        const f32 margin = ActorMargin(self, side, At(trail, i).field_0x10);
        const f32 reach = is_last ? stretch + radius : stretch;
        f32 distance = kFar_l3104e8;

        // The capsule swept over the stretch, as a quad.
        const Vector3 from = offset + prev;
        const UnkClipFlat_l3104e8 start(InSpace(from));
        const UnkClipFlat_l3104e8 end(InSpace(from + dir * reach));
        UnkTileOutline outline;
        AddCorner(&outline, start + up);
        AddCorner(&outline, start - up);
        AddCorner(&outline, end - up);
        AddCorner(&outline, end + up);
        fn_7100119f98(&outline, true);
        outline.field_0x2d = true;
        UnkClipPolygon_l3104e8 shape(&outline);

        if (fn_710030d92c(reinterpret_cast<UnkCastAura_l30d92c*>(self), reinterpret_cast<UnkCastShape_l30d92c*>(&shape),
                          &prev, &dir, &distance)) {
            distance -= margin + self->half_width;
            clear = false;
        }
        if (fn_710030d464(self, reinterpret_cast<UnkShape*>(&shape), &prev, &dir, &distance)) {
            distance -= self->half_width;
            clear = false;
        } else if (distance >= 0.0f && distance < kFar_l3104e8 && distance > reach) {
            cur.pos = dir * distance + prev;
            cur.walked = prev_point->walked + distance;
        }

        At(trail, i);  // read, and not used
        if (!clear) {
            // Something is in the way: end the trail `distance` past the previous point, which may be before it.
            u32 dropped = i + 1;
            if (!(distance >= 0.0f)) {
                const f32 target = prev_point->walked + distance;
                if (target < 0.0f) {
                    for (; i < Count(trail); ++i)
                        trail.data->field_0x11 = true;
                } else {
                    for (s32 j = static_cast<s32>(i) - 1; j >= 0; --j) {
                        UnkGhostAuraTrailPoint_l310164& before = At(trail, j);
                        if (before.walked < target) {
                            UnkGhostAuraTrailPoint_l310164& after = At(trail, j + 1);
                            const Vector3 to_after = Normalized(after.pos - before.pos);
                            after.walked = target;
                            after.pos = before.pos + to_after * (target - before.walked);
                            dropped = j + 2;
                            break;
                        }
                    }
                }
            } else {
                cur.pos = dir * distance + prev;
                cur.walked = prev_point->walked + distance;
            }
            for (u32 j = dropped; j < Count(trail); ++j)
                trail.data[j].field_0x11 = true;
            break;
        }
        prev = pos;
        prev_point = &cur;
    }

    fn_71003121b0(aura, trail, wanted);
    if (trail.count != 0) {
        const UnkGhostAuraTrailPoint_l310164 last = trail.data[trail.count - 1];
        *length = last.walked;
        *fraction = Clamp01(wanted / last.walked);
    }
    if (*length < 10.0f) {
        *length = 0.0f;
        *fraction = 1.0f;
        trail.count = 0;
    }
}
