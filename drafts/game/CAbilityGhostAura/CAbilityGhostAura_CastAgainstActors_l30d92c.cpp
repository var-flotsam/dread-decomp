// CAbilityGhostAura unit: tests a shape against the actors that are alive and, when one it touches is nearer than
// `*distance` along the direction, shortens `*distance` to it. Nothing is tested while the owner's own life says
// not to. Inferred names, layouts and comments are unchecked unless marked.
#include <math.h>

#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "game/CCollisionComponent.h"
#include "game/CLifeComponent.h"
#include "game/UnkCollisionShape.h"
#include "game/UnkManager_71726af468.h"
#include "game/UnkTU2509.h"
#include "game/UnkTU365.h"
#include "game/UnkVec3fOps.h"
#include "game/UnkXformNode.h"
#include "game/logic/collision/CAABoxShape2D.h"
#include "game/logic/collision/UnkColliderResult.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::math::Matrix44;
using base::math::Vector3;

extern void* g_unk_7101a22d68[];  // the ray query's vtable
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

static inline f32 Clamp(f32 v, f32 low, f32 high) {
    v = !(v >= high) ? v : high;
    return !(v < low) ? v : low;
}

static inline bool IsNearZero(f32 v) {
    return v - 1e-5f <= 0.0f && v + 1e-5f >= 0.0f;
}

// How far `delta` reaches along `dir`.
static inline f32 DistanceAlong(const Vector3& dir, const Vector3& delta) {
    f32 angle = acosf(Clamp(Dot(Normalized(dir), Normalized(delta)), -1.0f, 1.0f));
    return Length(delta) * cosf(angle);
}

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
                const bool touching = IsNearZero(along);
                const f32 nearest = *distance;
                if (!touching && along < nearest) {
                    *distance = along;
                    found = true;
                }
            }
        }
    }
    return found;
}
