// Unit 2702 (hint CAIComponent): plays the effect of a hit on the AI: finds where the hit's source touches the
// AI's colliders and which way the surface faces (in one of four ways, by the AI tunables), turns that away from
// the AI's own up direction and starts the effect there.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <float.h>
#include <math.h>

#include "base/UnkCountedArray.h"
#include "base/UnkDestructors.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/math/CVectorOps.h"
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "game/CAIManager/CTunableAIManager.h"
#include "game/CAutclastChargeAttack.h"
#include "game/CCharacterMovement.h"
#include "game/QueryCollisionTreeForTransformedShapeOverlaps.h"
#include "game/UnkActor.h"
#include "game/UnkFxObject_ovb0041.h"
#include "game/UnkGameManager.h"
#include "game/UnkModelManager.h"
#include "game/UnkSluggerPos.h"
#include "game/UnkTU134.h"
#include "game/UnkTU2702.h"
#include "game/UnkTU2739.h"
#include "game/UnkTU275.h"
#include "game/UnkTU365.h"
#include "game/UnkTU437.h"
#include "game/UnkTU54.h"
#include "game/logic/collision/CCircleShape2D.h"
#include "game/logic/collision/CCollider.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;
using base::math::Matrix44;
using base::math::Vector3;

struct UnkHitAnswer;
struct UnkRequest_l100d0c;
struct UnkSet_58cfc;
struct UnkBox_58cfc;
struct UnkSet_58958;
struct UnkShape_58958;
struct UnkXform_58958;
struct UnkBvhTree;
struct UnkBvhShape;
bool fn_7100d58cfc(UnkSet_58cfc* self, const UnkBox_58cfc* box, void* arg, u32 flags);
bool fn_7100d58958(UnkShape_58958* shape, const UnkXform_58958* xf, UnkSet_58958* set, const CVector2D* delta,
                   u32 mask, void* arg);

extern void* g_unk_7101a2e230[];  // vtable of the visitor that keeps every hit
__attribute__((visibility("hidden"))) extern const u8 g_unk_710164cf5c[];  // the circle's source

// ---- What the function reads ----

struct UnkFxBox_l100e04 {
    CVector3D min;
    CVector3D max;
};

struct UnkFxShape_l100e04 {
    struct VTable {
        void* unk_0x0[5];
        UnkFxBox_l100e04 (*bounds)(UnkFxShape_l100e04* self, const void* xform);  // 0x28
    };
    VTable* vtable;
    u8 xform[0x40];  // 0x8

    UnkFxBox_l100e04 Bounds() { return vtable->bounds(this, xform); }
};

// The collider that was hit.
struct UnkFxCollider_l100e04 {
    struct VTable {
        void* unk_0x0[0x13];
        void (*update_bounds)(UnkFxCollider_l100e04* self);  // 0x98
    };
    VTable* vtable;
    u8 pad_0x8[0x38];
    CVector2D min;  // 0x40
    CVector2D max;  // 0x48
    u8 pad_0x50[0x10];
    bool dirty;  // 0x60
    u8 pad_0x61[0xf7];
    UnkFxShape_l100e04* shape;  // 0x158

    // The length of its bounds' diagonal.
    f32 Diagonal() {
        if (dirty)
            vtable->update_bounds(this);
        return Length(max - min);
    }
};
static_assert(__builtin_offsetof(UnkFxCollider_l100e04, shape) == 0x158, "layout");

struct UnkFxHandle_l100e04 {
    u8 pad_0x0[0x10];
    UnkFxCollider_l100e04* object;  // 0x10
};

struct UnkFxRequest_l100e04 {
    void* owner;
    UnkFxHandle_l100e04* collider;
    s32 kind;      // 0x10
    Vector3 origin;  // 0x14

    UnkFxCollider_l100e04* Collider() const { return collider ? collider->object : nullptr; }
};

struct UnkFxAnimation_l100e04 {
    struct VTable {
        void* unk_0x0[0x50];
        Vector3 (*up)(UnkFxAnimation_l100e04* self);  // 0x280
    };
    VTable* vtable;
    u8 pad_0x8[0xf1];
    bool on_ground;  // 0xf9
};

struct UnkFxAI_l100e04 {
    u8 pad_0x0[0x30];
    UnkActor* owner;  // 0x30
};

struct UnkFxContainer_l100e04 {
    u8 pad_0x0[0x98];
    u8 colliders[0x10];  // 0x98
};

// The AI tunables, for the way the place of a hit is found.
struct UnkFxTunables_l100e04 {
    u8 pad_0x0[0x2c];
    u32 hit_mode;  // 0x2c
};

// ---- The collision queries ----

// A reference to a counted object, released when the count drops to zero.
struct UnkHitRef_l100e04 {
    base::RefCounted* ptr;

    UnkHitRef_l100e04() : ptr(nullptr) {}
    ~UnkHitRef_l100e04() {
        if (base::RefCounted* p = ptr) {
            if (--p->ref_count == 0)
                p->Delete();
        }
    }
};

struct UnkCollisionHit_l100e04 {
    UnkHitRef_l100e04 object;
    UnkHitRef_l100e04 field_0x8;
    s32 id;
    CVector3D point;  // 0x14
    CVector3D field_0x20;
    CVector3D normal;  // 0x2c
    u32 field_0x38;
    u32 flags;
    u32 field_0x40;

    UnkCollisionHit_l100e04()
        : id(-1), point{0.0f, 0.0f, 0.0f}, field_0x20{0.0f, 0.0f, 0.0f}, normal{0.0f, 0.0f, 0.0f}, field_0x38(0),
          flags(0), field_0x40(0) {}
};
static_assert(sizeof(UnkCollisionHit_l100e04) == 0x48, "UnkCollisionHit_l100e04 layout");

// The query's callback object: the closest hit so far and the sweep's origin.
struct UnkHitQuery_l100e04 {
    void** vtable;
    UnkCollisionHit_l100e04 hit;
    bool field_0x50;
    u32 field_0x54;
    CVector3D origin;  // 0x58
    u64 field_0x68;

    explicit UnkHitQuery_l100e04(const CVector3D& o) {
        vtable = g_unk_7101a20fa8 + 2;
        field_0x50 = false;
        origin.x = o.x;
        origin.y = o.y;
        origin.z = o.z;
        field_0x68 = 0;
    }
    ~UnkHitQuery_l100e04() { vtable = g_unk_7101a20ed8 + 2; }
};

// All the hits of one query (vtable g_unk_7101a23c58).
struct UnkHitList_l100e04 {
    void** vtable;
    base::UnkCountedArray<UnkCollisionHit_l100e04, 64> hits;  // 0x8

    UnkHitList_l100e04() {
        vtable = g_unk_7101a23c58 + 2;
        hits.count = 0;
    }
    ~UnkHitList_l100e04() {
        vtable = g_unk_7101a23c58 + 2;
        for (u64 i = 0; i < hits.count; i++)
            hits.begin()[i].~UnkCollisionHit_l100e04();
    }
};

struct UnkHitVisitor_l100e04 : UnkHitList_l100e04 {
    Vector3 origin;  // 0x120c
    u64 field_0x1218;
    u32 field_0x1220;

    explicit UnkHitVisitor_l100e04(const Vector3& from) : origin(from), field_0x1218(0), field_0x1220(0) {
        vtable = g_unk_7101a2e230 + 2;
    }
};
static_assert(__builtin_offsetof(UnkHitVisitor_l100e04, origin) == 0x120c, "visitor");

// Copies the vector word by word, as base::math::Vector3's assignment does.
static inline void Copy(CVector2D& to, const CVector2D& from) {
    reinterpret_cast<a_u32&>(to.x) = reinterpret_cast<const a_u32&>(from.x);
    reinterpret_cast<a_u32&>(to.y) = reinterpret_cast<const a_u32&>(from.y);
}

struct UnkFxSegment_l100e04 {
    CVector2D start;
    CVector2D end;
    CVector2D delta;

    UnkFxSegment_l100e04(const CVector2D& s, const CVector2D& e) {
        Copy(start, s);
        Copy(end, e);
        delta = e - s;
    }
};

// A circle collision shape built and destroyed in place.
struct UnkFxCircle_l100e04 {
    u8 data[0xb0];

    UnkFxCircle_l100e04(const void* source, f32 radius) {
        fn_7100d6169c(reinterpret_cast<UnkLavaDropsShape_A2_b71*>(this), source, radius);
    }
    ~UnkFxCircle_l100e04() { fn_7100d61750(reinterpret_cast<UnkLavaDropsShape_A2_b71*>(this)); }
};

// ---- Small helpers ----

static inline CVector3D Position(const UnkActor* actor) {
    return CVector3D{actor->field_0x44, actor->field_0x54, actor->field_0x64};
}

static inline Vector3 Translation(const Matrix44& m) { return Vector3(m.m[3], m.m[7], m.m[11]); }

static inline Vector3 Up(const Matrix44& m) { return Vector3(m.m[1], m.m[5], m.m[9]); }

static inline const CVector3D& Plain(const Vector3& v) { return reinterpret_cast<const CVector3D&>(v); }

static inline CVector3D Components(const Vector3& v) { return CVector3D{v.x, v.y, v.z}; }

static inline bool Near(f32 a, f32 b, f32 tolerance) { return a - tolerance <= b && a + tolerance >= b; }

static inline bool IsZero(const Vector3& v) {
    return Near(v.x, 0.0f, 0.00001f) && Near(v.y, 0.0f, 0.00001f) && Near(v.z, 0.0f, 0.00001f);
}

static inline UnkModelManager* ModelManager() {
    UnkModelManager* manager = g_unk_71726b0cd8;
    if (!manager) {
        manager = static_cast<UnkModelManager*>(AllocateObject(0x1e8, 0x3f));
        fn_71011a870c(manager);
        g_unk_71726b0cd8 = manager;
    }
    return manager;
}

// Starts the effect `path` names, once, at a place.
static inline void PlayEffect(UnkModelManager* manager, const base::global::CFilePathStrId* path, Vector3 position,
                              Vector3 rotation, Vector3 scale) {
    UnkFxObject_ovb0041* fx = fn_71003b7db0(manager, path, 0, 1);
    if (!fx)
        return;
    fx->vtable->set_position(fx, &position);
    fx->vtable->set_rotation(fx, &rotation);
    fx->vtable->set_scale(fx, &scale);
    fn_7100146dac(reinterpret_cast<UnkSwitchObject*>(fx), true);
    fx->vtable->set_loop(fx, true);
    fx->vtable->set_speed(fx, -1.0f);
    fn_71011a9bb4(manager, fx);
}

// The mean of the hits' normals, the nearer to `point` a hit is the more it counts.
static inline void WeighNormals(base::UnkCountedArray<UnkCollisionHit_l100e04, 64>& hits, const CVector3D& point,
                                CVector3D& dir) {
    UnkScopedVector275<f32> weights(8);
    const f32 far = 2500.0f;
    f32 nearest = FLT_MAX;
    u32 i = 0;
    for (UnkCollisionHit_l100e04* hit = hits.begin(); hit != hits.end(); ++hit, ++i) {
        if (i < weights.capacity) {
            f32 distance = LengthSq(hit->point - point);
            distance = !(distance >= far) ? distance : far;
            weights.GrowAt(i) = distance;
            nearest = distance < nearest ? distance : nearest;
        }
    }
    if (nearest < far) {
        dir = CVector3D{0.0f, 0.0f, 0.0f};
        f32 total = 0.0f;
        i = 0;
        for (UnkCollisionHit_l100e04* hit = hits.begin(); hit != hits.end(); ++hit, ++i) {
            if (i < weights.count) {
                f32 weight = 1.0f - (weights.data[i] - nearest) / (far - nearest);
                weight = weight * weight;
                weights.data[i] = weight;
                total += weight;
            }
        }
        i = 0;
        for (UnkCollisionHit_l100e04* hit = hits.begin(); hit != hits.end(); ++hit, ++i)
            dir = dir + hit->normal * (weights.GrowAt(i) / total);
        dir.x /= total;
        dir.y /= total;
        dir.z /= total;
    }
}

void fn_7101100e04(UnkHitAnswer* self_, void* actor_, UnkRequest_l100d0c* request_, base::global::CFilePathStrId* path) {
    UnkFxAI_l100e04* self = reinterpret_cast<UnkFxAI_l100e04*>(self_);
    const UnkActor* actor = static_cast<const UnkActor*>(actor_);
    const UnkFxRequest_l100e04* request = reinterpret_cast<const UnkFxRequest_l100e04*>(request_);
    if (path->data == &g_file_path_pool->empty)
        return;

    Vector3 point = request->origin;
    CVector3D source = Position(actor);
    void* source_body = actor ? actor->field_0x1f8 : nullptr;
    UnkSluggerPos anchor = fn_71011008a8(self, 0);
    Vector3 target = reinterpret_cast<const Vector3&>(anchor);
    const CVector3D start = Components(target);
    UnkFxCollider_l100e04* collider = request->Collider();
    if (collider) {
        target = Translation(fn_7100d36a2c(reinterpret_cast<UnkShape*>(collider)));
        if (IsZero(target) && collider->shape) {
            UnkFxBox_l100e04 box = collider->shape->Bounds();
            target = Vector3((box.min.x + box.max.x) * 0.5f, (box.min.y + box.max.y) * 0.5f,
                             (box.min.z + box.max.z) * 0.5f);
        }
    }

    void* own_body = self->owner->field_0x1f8;
    UnkFxContainer_l100e04* container = reinterpret_cast<UnkFxContainer_l100e04*>(self->owner->field_0x2a0);
    CVector3D dir = Plain(point) - start;
    switch (reinterpret_cast<const UnkFxTunables_l100e04*>(&g_tunable_ai_manager)->hit_mode) {
    case 0:
        dir = Plain(point) - start;
        break;
    case 1: {
        // The line from the source to the collider against the AI's colliders.
        CVector2D from;
        fn_710007b430(&from, &source);
        CVector2D to;
        fn_710007b430(&to, &Plain(target));
        UnkFxSegment_l100e04 line(from, to);
        UnkHitQuery_l100e04 query(CVector3D{from.x, from.y, 0.0f});
        if (container && fn_7100d58cfc(reinterpret_cast<UnkSet_58cfc*>(container->colliders),
                                       reinterpret_cast<const UnkBox_58cfc*>(&line), &query, 2)) {
            dir = query.hit.normal;
            point = reinterpret_cast<const Vector3&>(query.hit.point);
        }
        break;
    }
    case 2: {
        // The source's body moved through the collider, against the world.
        CVector2D from;
        fn_710007b430(&from, &source);
        CVector2D to;
        fn_710007b430(&to, &Plain(target));
        CVector2D way = to - from;
        Normalize(way);
        from = from - way * 5.0f;
        if (own_body)
            from = from - way * fn_7100977b20(own_body);
        if (source_body)
            from = from - way * fn_7100977b20(source_body);
        const f32 reach = collider->Diagonal() * 0.5f;
        to.x += way.x * reach;
        to.y += way.y * reach;
        CVector2D delta = to - from;
        UnkHitQuery_l100e04 query(CVector3D{from.x, from.y, 0.0f});
        UnkGameManagerSub_0x608* sub = g_unk_7101d47310->field_0x608;
        UnkBvhTree* tree = sub ? static_cast<UnkBvhTree*>(sub->field_0x820) : nullptr;
        if (tree && source_body) {
            UnkShape* shape = fn_7100976588(static_cast<UnkFlagged*>(source_body));
            if (fn_7100d5b720(tree, 0x100, reinterpret_cast<UnkBvhShape*>(shape), &delta, &query)) {
                dir = query.hit.normal;
                point = reinterpret_cast<const Vector3&>(query.hit.point);
            }
        }
        break;
    }
    case 3: {
        // A circle as wide as the source's body, against the AI's colliders: every hit, the nearer to the
        // first one the more it counts.
        CVector2D from;
        fn_710007b430(&from, &source);
        CVector2D to;
        fn_710007b430(&to, &Plain(target));
        CVector2D way = to - from;
        Normalize(way);
        from = from - way * 5.0f;
        if (own_body)
            from = from - way * fn_7100977b20(own_body);
        f32 radius = 0.0f;
        if (source_body) {
            from = from - way * fn_7100977b20(source_body);
            radius = fn_7100977b20(source_body);
        }
        CVector2D delta = to - from;
        UnkHitVisitor_l100e04 visitor(point);
        Matrix44 xform;
        base::math::CopyMatrix(&xform, g_unk_7101a1a680);
        CVector2D offset;
        Copy(offset, from);
        xform.m[3] = xform.m[3] + offset.x;
        xform.m[7] = xform.m[7] + offset.y;
        xform.m[11] = xform.m[11] + 0.0f;
        UnkFxCircle_l100e04 circle(g_unk_710164cf5c, radius);
        if (container && fn_7100d58958(reinterpret_cast<UnkShape_58958*>(&circle),
                                       reinterpret_cast<const UnkXform_58958*>(&xform),
                                       reinterpret_cast<UnkSet_58958*>(container->colliders), &delta, 0x100,
                                       &visitor)) {
            point = reinterpret_cast<const Vector3&>(visitor.hits.begin()->point);
            WeighNormals(visitor.hits, Plain(point), dir);
        }
        break;
    }
    }

    dir = Normalized(CVector3D{dir.x, dir.y, 0.0f});
    UnkActor* owner = self->owner;
    UnkFxAnimation_l100e04* animation = static_cast<UnkFxAnimation_l100e04*>(owner->field_0x218);
    bool on_ground = animation && animation->on_ground;
    Vector3 up = Up(fn_710002614c(reinterpret_cast<const Matrix44*>(owner->field_0x38)));
    if (!on_ground) {
        if (animation)
            up = animation->vtable->up(animation);
        if (Dot(dir, Plain(up)) < -0.001f) {
            // It points into the surface the AI stands on: along that surface instead.
            CVector3D along = {-up.y, up.x, 0.0f};
            if (Dot(dir, along) > 0.0f)
                dir = along;
            else
                dir = CVector3D{up.y, -up.x, 0.0f};
        }
    }
    if (Dot(dir, CVector3D{source.x - anchor.x, 0.0f, 0.0f}) < -0.001f) {
        dir.x = 0.0f;
        dir = Normalized(dir);
    }

    // The angles of the direction; the callee takes it by reference, as a vector copied by hand is passed.
    const Vector3 rotation = reinterpret_cast<Vector3 (*)(const CVector3D&)>(fn_710007a7f0)(dir);
    PlayEffect(ModelManager(), path, point, rotation, Vector3(1.0f, 1.0f, 1.0f));
}
