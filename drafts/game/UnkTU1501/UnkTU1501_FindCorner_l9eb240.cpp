// UnkTU1501 (CSamusMovement's unit): looks for the corner of a floor and a wall next to a position, where nothing
// else is in the way: gives the point on the floor, the wall's normal, the point clear of both and, when asked,
// the two hits. Inferred names, layouts and comments are unchecked unless marked.
#include <math.h>

#include "base/RefCounted.h"
#include "base/UnkPlane.h"
#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAbilityShinespark.h"
#include "game/CFrozenComponent.h"
#include "game/UnkActor.h"
#include "game/UnkGameManager.h"
#include "game/UnkHitArray_l9ebbd8.h"
#include "game/UnkTU2510.h"
#include "game/UnkVec3fOps.h"
#include "game/logic/collision/CCircleShape2D.h"
#include "reflected/CCharClassAIComponent.h"
#include "types.h"

using base::math::CVector3D;
using base::math::Vector3;

struct UnkPlane108;
f32 fn_7100110c54(UnkPlane* self, const CVector3D* normal, const CVector3D* point);
bool fn_7100110db8(const CVector3D* a, const CVector3D* b, const UnkPlane108* plane, CVector3D* out);
UnkHitEntry_l9ebbd8* fn_71009ebbd8(UnkHitArray_l9ebbd8* self, UnkHitEntry_l9ebbd8* pos);

struct UnkHangMovement_l9a2a84 {
    u8 pad_0x0[0x30];
    UnkActor* owner;  // 0x30
    u8 pad_0x38[0x3c8 - 0x38];
    u32 mask;  // 0x3c8
};

struct UnkAI_l9eb240 {
    u8 pad_0x0[0x1610];
    CCharClassAIComponent* definition;  // 0x1610
};

// The component of the actor that a hit is on.
struct UnkHitComponent_l9eb240 : base::reflection::ReflectedObject {
    u8 pad_0x8[0x28];
    UnkActor* owner;  // 0x30
};

struct UnkFrozen_l9eb240 {
    void** vtable;

    bool vf_0x170() { return reinterpret_cast<bool (*)(UnkFrozen_l9eb240*)>(vtable[0x170 / 8])(this); }
};

struct UnkHitShape_l9eb240 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual u32 GetType();
};

struct UnkHitTarget_l9eb240 {
    u8 pad_0x0[0x10];
    UnkHitComponent_l9eb240* component;  // 0x10
    u8 pad_0x18[0x140];
    UnkHitShape_l9eb240* shape;  // 0x158
};

struct UnkHitHandle_l9eb240 : base::RefCounted {
    UnkHitTarget_l9eb240* target;  // 0x10
};

typedef UnkHitEntry_l9ebbd8 UnkHit_l9eb240;

static inline const Vector3& Vec(const UnkHitVec_ld5b268& v) {
    return reinterpret_cast<const Vector3&>(v);
}

// Up to eight hits in place.
struct UnkHitStorage_l9eb240 {
    u32 count;
    u8 storage[8 * sizeof(UnkHit_l9eb240)];


    UnkHit_l9eb240* begin() { return reinterpret_cast<UnkHit_l9eb240*>(storage); }
    UnkHit_l9eb240* end() { return begin() + count; }
    void DestroyAll() {
        for (u64 i = 0; i < count; i++)
            begin()[i].~UnkHit_l9eb240();
    }
    void Clear() {
        DestroyAll();
        count = 0;
    }
};

static inline void Erase(UnkHitStorage_l9eb240& hits, UnkHit_l9eb240* hit) {
    fn_71009ebbd8(reinterpret_cast<UnkHitArray_l9ebbd8*>(&hits), hit);
}

// The hits of one query.
struct UnkHitList_l9eb240 {
    void** vtable;
    UnkHitStorage_l9eb240 hits;  // 0x8

    UnkHitList_l9eb240() {
        vtable = g_unk_7101a23478 + 2;
        hits.count = 0;
    }
    ~UnkHitList_l9eb240() {
        vtable = g_unk_7101a23478 + 2;
        hits.DestroyAll();
    }
};

// A circle shape around a point.
struct UnkCircle_l9eb240 {
    u8 data[0xb0];

    UnkCircle_l9eb240(const Vector3& center, f32 radius) {
        fn_7100d6169c(reinterpret_cast<UnkLavaDropsShape_A2_b71*>(this), &center, radius);
    }
    ~UnkCircle_l9eb240() { fn_7100d61750(reinterpret_cast<UnkLavaDropsShape_A2_b71*>(this)); }
};

static inline bool Overlaps(UnkTree* tree, u32 mask, UnkCircle_l9eb240& circle, UnkHitList_l9eb240& query) {
    return QueryCollisionTreeForTransformedShapeOverlaps(tree, mask, reinterpret_cast<UnkShape*>(&circle),
                                                         reinterpret_cast<const UnkMtx44*>(&g_unk_7101a1a680), &query, 1);
}

static inline bool Within(f32 a, f32 b, f32 tolerance) {
    return a + tolerance >= b && a - tolerance <= b;
}

static inline bool IsNear(const UnkHitVec_ld5b268& a, const UnkHitVec_ld5b268& b) {
    return Within(a.x, b.x, 0.001f) && Within(a.y, b.y, 0.001f) && Within(a.z, b.z, 0.001f);
}

// The collision component that a hit is on.
static inline UnkHitComponent_l9eb240* ComponentOf(const UnkHit_l9eb240& hit) {
    UnkHitHandle_l9eb240* handle = static_cast<UnkHitHandle_l9eb240*>(hit.object.ptr);
    if (!handle || !handle->target)
        return nullptr;
    UnkHitComponent_l9eb240* component = handle->target->component;
    if (!component)
        return nullptr;
    return fn_710009d50c(component->refl_GetDynamicClass(), fn_710085fc44()) ? component : nullptr;
}

// Whether a hit is on a frozen enemy that the player may not jump off.
static inline bool IsFrozenEnemy(const UnkHit_l9eb240& hit) {
    UnkHitComponent_l9eb240* component = ComponentOf(hit);
    if (!component)
        return false;
    UnkFrozen_l9eb240* frozen = static_cast<UnkFrozen_l9eb240*>(component->owner->field_0x2c8);
    return frozen && fn_71007f9f20(frozen) && !fn_71007f9fd0(reinterpret_cast<UnkFrostbiteComponent*>(frozen)) &&
           !frozen->vf_0x170();
}

static inline bool ForbidsJump(const UnkHit_l9eb240& hit) {
    UnkHitComponent_l9eb240* component = ComponentOf(hit);
    if (!component)
        return false;
    UnkAI_l9eb240* ai = static_cast<UnkAI_l9eb240*>(component->owner->field_0x240);
    return ai && !ai->definition->bPlayerCanJump;
}

static inline bool IsOnShape(const UnkHit_l9eb240& hit, u32 type) {
    UnkHitHandle_l9eb240* handle = static_cast<UnkHitHandle_l9eb240*>(hit.object.ptr);
    return handle && handle->target && handle->target->shape && handle->target->shape->GetType() == type;
}

static inline Vector3 Scaled(f32 s, const Vector3& v) {
    return Vector3(s * v.x, s * v.y, s * v.z);
}

static inline void CopyHit(UnkHit_l9eb240* to, const UnkHit_l9eb240& from) {
    if (to != &from)
        *to = from;
}

static inline bool CrossPlane(const Vector3& a, const Vector3& b, const UnkHit_l9eb240& hit, Vector3* out) {
    UnkPlane plane;
    fn_7100110c54(&plane, reinterpret_cast<const CVector3D*>(&hit.normal), reinterpret_cast<const CVector3D*>(&hit.point));
    return fn_7100110db8(reinterpret_cast<const CVector3D*>(&a), reinterpret_cast<const CVector3D*>(&b),
                         reinterpret_cast<const UnkPlane108*>(&plane), reinterpret_cast<CVector3D*>(out));
}

bool fn_71009eb240(UnkHangMovement_l9a2a84* movement, const Vector3& position, const Vector3& direction,
                   Vector3& out_a, Vector3& out_b, Vector3& out_c, void* extra_a, void* extra_b) {
    UnkActor* owner = movement->owner;
    if (!owner)
        return false;
    f32 radius = owner->field_0x37c * 1.05f;
    UnkGameManagerSub_0x608* collision = g_unk_7101d47310->field_0x608;
    UnkTree* tree = collision ? static_cast<UnkTree*>(collision->field_0x820) : nullptr;

    UnkHitList_l9eb240 query;
    UnkHitStorage_l9eb240& hits = query.hits;
    UnkCircle_l9eb240 circle(position, radius);
    if (!Overlaps(tree, movement->mask, circle, query))
        return false;
    if (hits.count > 2) {
        // Too many: only what is closer.
        hits.Clear();
        UnkCircle_l9eb240 closer(position, radius * 0.5f);
        if (!Overlaps(tree, movement->mask, closer, query))
            return false;
    }

    for (UnkHit_l9eb240* hit = hits.begin(); hit != hits.end(); ++hit) {
        // One hit for each place.
        for (UnkHit_l9eb240* other = hit + 1; other != hits.end(); ++other) {
            if (IsNear(hit->point, other->point) && IsNear(hit->normal, other->normal)) {
                Erase(hits, other);
                break;
            }
        }
    }
    if (hits.count != 2)
        return false;

    UnkHit_l9eb240* wall = nullptr;
    UnkHit_l9eb240* floor = nullptr;
    for (UnkHit_l9eb240* hit = hits.begin(); hit != hits.end(); ++hit) {
        if (ForbidsJump(*hit) && IsFrozenEnemy(*hit))
            return false;
        if (IsOnShape(*hit, 2))
            return false;
        if (hit->normal.y > 0.99f)
            floor = hit;
        else if (fabsf(hit->normal.x) > 0.99f && Dot(-Vec(hit->normal), direction) >= 0.0f)
            wall = hit;
    }
    if (!wall || !floor)
        return false;

    Vector3 clear(0.0f, 0.0f, 0.0f);
    Vector3 reach = Scaled(owner->field_0x37c, direction) * 2.0f;
    Vector3 start = position - reach;
    Vector3 end = position;
    end = end + reach;
    if (!CrossPlane(start, end, *wall, &clear))
        return false;
    clear = Scaled(owner->field_0x37c, Vec(wall->normal)) + clear;
    hits.Clear();

    start = clear;
    end = clear;
    Vector3 up(0.0f, owner->field_0x37c * 3.0f, 0.0f);
    start = start - up;
    end = end + up;
    if (!CrossPlane(start, end, *floor, &out_a))
        return false;
    start = Scaled(owner->field_0x37c, direction) + out_a;
    {
        UnkCircle_l9eb240 beyond(start, owner->field_0x37c);
        if (!Overlaps(tree, movement->mask, beyond, query))
            return false;
    }
    UnkCircle_l9eb240 around(clear, owner->field_0x37c * 0.5f);
    if (Overlaps(tree, movement->mask, around, query))
        return false;
    out_c = clear;
    out_b = Vec(wall->normal);
    if (extra_a)
        CopyHit(static_cast<UnkHit_l9eb240*>(extra_a), *wall);
    if (extra_b)
        CopyHit(static_cast<UnkHit_l9eb240*>(extra_b), *floor);
    return true;
}
