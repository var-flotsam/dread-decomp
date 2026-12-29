// Unit 1036: where a Scourge attacks from. The two half circles around its target are followed for the point its
// own path meets closest to the target; the nearer of the two is taken. Without one the place is the actor's own
// (or its movement's), and the result is false.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/math/CVector.h"
#include "base/math/CVectorOps.h"
#include "base/math/UnkSegment2D.h"
#include "base/math/Vector3.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CEnemyMovement.h"
#include "game/UnkActor.h"
#include "game/UnkManager_71726af468.h"
#include "game/UnkTU109.h"
#include "game/UnkTU1122.h"
#include "game/UnkTU55.h"
#include "game/logic/collision/CPolygonCollectionShape.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;
using base::math::Vector3;
using base::reflection::ReflectedObject;

struct UnkPath_b0151;
struct UnkPathCtx_b0151;
struct UnkArcCache;
struct UnkScourgeAI_710069f92c;

UnkVec2Result fn_710035f500(UnkPath_b0151* path, UnkPath_b0151* other, CVector2D* point, UnkPathCtx_b0151* ctx);
bool fn_71006f3494(UnkArcCache* self, const Vector3* pos, UnkTileOutlines* outA, UnkTileOutlines* outB);
bool fn_710069f92c(UnkScourgeAI_710069f92c* self, base::math::CVector3D* out);

extern char g_unk_7101a62700[] __attribute__((visibility("hidden")));

// The POLYCOLLECTION2D shape.
struct UnkOutlines_l6a0d7c {
    u8 pad_0x0[0xa8];
    u8 polygons[0x8];  // 0xa8, a pool
    u32 count;         // 0xb0
    u8 pad_0xb4[0x6c];

    UnkOutlines_l6a0d7c() { fn_7100d62b04(this); }
    ~UnkOutlines_l6a0d7c() { fn_7100d62bd8(this); }

    UnkTileOutlines* Get() { return reinterpret_cast<UnkTileOutlines*>(this); }
};
static_assert(sizeof(UnkOutlines_l6a0d7c) == 0x120, "layout");

// A std::function over the actor, as the path search takes its visitor (a vtable and the capture in place).
struct UnkVisitorBase_l6a0d7c {
    void** vtable;

    void Destroy() { reinterpret_cast<void (*)(UnkVisitorBase_l6a0d7c*)>(vtable[0x20 / 8])(this); }
    void DestroyDeallocate() { reinterpret_cast<void (*)(UnkVisitorBase_l6a0d7c*)>(vtable[0x28 / 8])(this); }
};
struct alignas(16) UnkVisitor_l6a0d7c {
    UnkVisitorBase_l6a0d7c callable;
    UnkActor* actor;
    u8 pad_0x10[0x10];
    UnkVisitorBase_l6a0d7c* target;  // 0x20

    explicit UnkVisitor_l6a0d7c(UnkActor* a) {
        callable.vtable = reinterpret_cast<void**>(g_unk_7101a62700);
        actor = a;
        target = &callable;
    }
    ~UnkVisitor_l6a0d7c() {
        if (static_cast<void*>(&callable) == target)
            target->Destroy();
        else if (target)
            target->DestroyDeallocate();
    }
};
static_assert(sizeof(UnkVisitor_l6a0d7c) == 0x30, "layout");

struct UnkMovementPlace_l6a0d7c {
    u8 pad_0x0[0x8c];
    CVector2D field_0x8c;
};
struct UnkMovement_l6a0d7c {
    u8 pad_0x0[0x8e8];
    UnkMovementPlace_l6a0d7c place;
};

static inline ReflectedObject* ScourgeAI(UnkActor* actor) {
    ReflectedObject* ai = static_cast<ReflectedObject*>(actor->field_0x240);
    return ai && fn_710009d50c(ai->refl_GetDynamicClass(), fn_710069ef44()) ? ai : nullptr;
}

static inline Vector3 Position(const UnkActor* actor) {
    return Vector3(actor->field_0x44, actor->field_0x54, actor->field_0x64);
}

// A position without its height.
struct UnkFlat_l6a0d7c : CVector2D {
    explicit UnkFlat_l6a0d7c(const Vector3& v) { fn_710007b430(this, reinterpret_cast<const CVector3D*>(&v)); }
};

static inline void MoveTo(CVector2D& point, const Vector3& v) {
    fn_710007b444(&point, reinterpret_cast<const UnkVec3*>(&v));
}
static inline void MoveTo(CVector2D& point, const UnkVec2Result& v) {
    point.x = v.x;
    point.y = v.y;
}

static inline UnkManager_71726af468* Manager() {
    if (!g_unk_71726af468) {
        UnkManager_71726af468* manager =
            static_cast<UnkManager_71726af468*>(AllocateObject(sizeof(UnkManager_71726af468), 0x3f));
        fn_7100da7e2c(manager);
        g_unk_71726af468 = manager;
    }
    return g_unk_71726af468;
}

static inline bool IsWithinOne(f32 value, f32 center) { return center - 1.0f <= value && center + 1.0f >= value; }

static inline bool IsWithinOne(const CVector2D& value, const CVector2D& center) {
    return IsWithinOne(value.x, center.x) && IsWithinOne(value.y, center.y);
}

static inline UnkPath_b0151* FirstOutline(UnkOutlines_l6a0d7c& outlines) {
    return reinterpret_cast<UnkPath_b0151*>(
        ResolveHandleToPoolSlot(reinterpret_cast<UnkPool_0x48*>(outlines.polygons), 0));
}

// fn_710035f500 takes its visitor by value: the caller destroys it.
using UnkClosestFn_l6a0d7c = UnkVec2Result (*)(UnkPath_b0151*, UnkPath_b0151*, const CVector2D&, UnkVisitor_l6a0d7c);

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
bool fn_71006a0d7c(void*, UnkActor* actor, Vector3* out) {
    if (!actor)
        return false;
    ReflectedObject* ai = ScourgeAI(actor);
    UnkActor* target = fn_7100d7c990(actor);
    UnkMovementPlace_l6a0d7c* place = nullptr;
    if (UnkMovement_l6a0d7c* movement = static_cast<UnkMovement_l6a0d7c*>(actor->field_0x218))
        place = fn_71010cc3a4(movement) == 1 ? &movement->place : nullptr;
    if (!ai || !target)
        return false;

    Vector3 pos = Position(actor);
    if (place)
        pos = Vector3(place->field_0x8c.x, place->field_0x8c.y, 0.0f);
    UnkOutlines_l6a0d7c right;
    UnkOutlines_l6a0d7c left;
    Vector3 center = Position(target);
    if (!fn_710069f92c(reinterpret_cast<UnkScourgeAI_710069f92c*>(ai), reinterpret_cast<CVector3D*>(&center)))
        return false;
    if (!fn_71006f3494(reinterpret_cast<UnkArcCache*>(Manager()->field_0x5e0), &center, right.Get(), left.Get()))
        return false;

    CVector2D a = {0.0f, 0.0f};
    CVector2D b = {0.0f, 0.0f};
    auto* follower = static_cast<UnkPathFollower_l702ec4*>(actor->field_0x240);
    UnkPath_b0151* path = reinterpret_cast<UnkPath_b0151*>(&follower->path);
    UnkClosestFn_l6a0d7c find_closest = reinterpret_cast<UnkClosestFn_l6a0d7c>(fn_710035f500);
    bool found_a = false;
    if (right.count != 0) {
        MoveTo(a, find_closest(path, FirstOutline(right), UnkFlat_l6a0d7c(Position(target)), UnkVisitor_l6a0d7c(actor)));
        if (IsWithinOne(UnkFlat_l6a0d7c(Position(target)), a))
            MoveTo(a, Position(actor));
        else
            found_a = true;
    }
    bool found_b = false;
    if (left.count != 0) {
        MoveTo(b, find_closest(path, FirstOutline(left), UnkFlat_l6a0d7c(Position(target)), UnkVisitor_l6a0d7c(actor)));
        if (IsWithinOne(UnkFlat_l6a0d7c(Position(target)), b))
            MoveTo(b, Position(actor));
        else
            found_b = true;
    }

    bool found = true;
    if (found_a && found_b) {
        f32 distance_a = LengthSq(a - UnkFlat_l6a0d7c(Position(target)));
        f32 distance_b = LengthSq(b - UnkFlat_l6a0d7c(Position(target)));
        if (distance_a < distance_b)
            pos = Vector3(a.x, a.y, 0.0f);
        else
            pos = Vector3(b.x, b.y, 0.0f);
    } else if (found_a) {
        pos = Vector3(a.x, a.y, 0.0f);
    } else if (found_b) {
        pos = Vector3(b.x, b.y, 0.0f);
    } else {
        found = false;
    }
    *out = pos;
    return found;
}
