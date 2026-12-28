// Unit 958: whether an actor's way to a goal is blocked: asks the navigation manager for a path, tests the
// mover's shape at the actor's position, then tests the path's outline as a polygon against the target's
// movement shape.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/RefCounted.h"
#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CCharacterMovement.h"
#include "game/UnkActor.h"
#include "game/UnkGameManager.h"
#include "game/UnkMatrix44_7100078c9c.h"
#include "game/UnkNavMeshManager.h"
#include "game/UnkShape.h"
#include "game/UnkTU108.h"
#include "game/UnkTU2509.h"
#include "game/UnkTU2510.h"
#include "game/UnkTU2568.h"
#include "game/UnkTU357.h"
#include "game/UnkTU365.h"
#include "game/UnkTU54.h"
#include "game/UnkTileOutline.h"
#include "game/logic/collision/CCollider.h"
#include "game/logic/collision/CPolygonCollectionShape.h"
#include "game/logic/collision/UnkColliderResult.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;
using base::math::Vector3;

struct UnkVec3_71003e6530;

// A point of a path.
struct UnkPathPoint_l63b7ac {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual const Vector3* GetPosition();  // vf_0x18
};

// One route of a path: its points.
struct UnkRoute_l63b7ac {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual u32 GetCount();                             // vf_0x28
    virtual UnkPathPoint_l63b7ac* GetPoint(u32 index);  // vf_0x30
};

// The path the navigation manager fills.
struct UnkPath_l63b7ac {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual UnkRoute_l63b7ac* GetRoute(u32 index);  // vf_0x30
};

struct UnkNavQueryStorage_l63b7ac {
    u8 storage[0x1b8];

    UnkNavQueryStorage_l63b7ac() { fn_710028659c(Get()); }
    ~UnkNavQueryStorage_l63b7ac() { fn_7100286624(reinterpret_cast<UnkStruct_7100286624*>(this)); }
    UnkNavQuery* Get() { return reinterpret_cast<UnkNavQuery*>(this); }
};

struct UnkHitComponent_l63b7ac : base::reflection::ReflectedObject {
    u8 pad_0x8[0x28];
    UnkActor* owner;  // 0x30
};

struct UnkHitNode_l63b7ac {
    u8 pad_0x0[0x10];
    UnkHitComponent_l63b7ac* component;  // 0x10
};

struct UnkHitObject_l63b7ac : base::RefCounted {
    UnkHitNode_l63b7ac* node;  // 0x10
};

template <class T>
struct UnkHitRef_l63b7ac {
    T* ptr;

    UnkHitRef_l63b7ac() : ptr(nullptr) {}
    ~UnkHitRef_l63b7ac() {
        if (T* p = ptr) {
            if (--p->ref_count == 0)
                p->Delete();
        }
    }
};

struct UnkHitVec_l63b7ac {
    f32 x, y, z;
    UnkHitVec_l63b7ac(f32 x_, f32 y_, f32 z_) : x(x_), y(y_), z(z_) {}
};

struct UnkCollisionHit_l63b7ac {
    UnkHitRef_l63b7ac<UnkHitObject_l63b7ac> object;
    UnkHitRef_l63b7ac<base::RefCounted> field_0x8;
    s32 id;
    UnkHitVec_l63b7ac point;
    UnkHitVec_l63b7ac field_0x20;
    UnkHitVec_l63b7ac normal;
    u32 field_0x38;
    u32 flags;
    u32 field_0x40;

    UnkCollisionHit_l63b7ac()
        : id(-1), point(0.0f, 0.0f, 0.0f), field_0x20(0.0f, 0.0f, 0.0f), normal(0.0f, 0.0f, 0.0f), field_0x38(0),
          flags(0), field_0x40(0) {}
};

struct UnkOverlapQuery_l63b7ac {
    void** vtable;
    UnkCollisionHit_l63b7ac hit;
    bool field_0x50;
    u32 field_0x54;
    CVector3D origin;
    u64 field_0x68;

    explicit UnkOverlapQuery_l63b7ac(const Vector3& at) {
        vtable = g_unk_7101a20fa8 + 2;
        field_0x50 = false;
        origin.x = at.x;
        origin.y = at.y;
        origin.z = at.z;
        field_0x68 = 0;
    }
    ~UnkOverlapQuery_l63b7ac() { vtable = g_unk_7101a20ed8 + 2; }
};
static_assert(sizeof(UnkOverlapQuery_l63b7ac) == 0x70, "layout");

struct UnkPolygonShape_l63b7ac {
    u8 storage[0x120];

    UnkPolygonShape_l63b7ac() { fn_7100d62b04(this); }
    ~UnkPolygonShape_l63b7ac() { fn_7100d62bd8(this); }
};

struct UnkMover_l63b7ac {
    u8 pad_0x0[0x3cc];
    u32 mask;  // 0x3cc
};

struct UnkMoverOwner_l63b7ac {
    u8 pad_0x0[0x218];
    UnkMover_l63b7ac* movement;  // 0x218
};

struct UnkMoverComponent_l63b7ac {
    u8 pad_0x0[0x10];
    UnkMoverOwner_l63b7ac* owner;  // 0x10
};

struct UnkPathTester_l63b7ac {
    u8 pad_0x0[0xa0];
    UnkMoverComponent_l63b7ac* component;  // 0xa0
};

static inline UnkNavMeshManager* NavManager_l63b7ac() {
    if (!g_unk_71726a4510) {
        UnkNavMeshManager* m = static_cast<UnkNavMeshManager*>(AllocateObject(0x62ec8, 0x3f));
        fn_7100ebf278(m);
        g_unk_71726a4510 = m;
    }
    return g_unk_71726a4510;
}

static inline UnkShapeTester_A5_b68* Tester_l63b7ac() {
    if (!g_unk_71726a47a0) {
        UnkShapeTester_A5_b68* t = static_cast<UnkShapeTester_A5_b68*>(AllocateObject(8, 0x3f));
        fn_7100d5134c(t);
        g_unk_71726a47a0 = t;
    }
    return g_unk_71726a47a0;
}

static inline Vector3 Translation_l63b7ac(const UnkActor* actor) {
    return Vector3(actor->field_0x44, actor->field_0x54, actor->field_0x64);
}

// A point projected on the plane.
struct UnkFlatPoint_l63b7ac : CVector2D {
    explicit UnkFlatPoint_l63b7ac(const Vector3& v) {
        fn_710007b430(this, &reinterpret_cast<const CVector3D&>(v));
    }
};

// Appends a point of the plane (z 0).
static inline void AddPoint_l63b7ac(UnkTileOutline& outline, const CVector2D& p) {
    UnkTilePoint point = {p.x, p.y, 0.0f};
    fn_7100118b94(&outline, reinterpret_cast<UnkVec3_71003e6530*>(&point));
}

// The query's start and goal, projected on the plane.
static inline void SetStart_l63b7ac(UnkNavQuery* query, const Vector3& at) {
    CVector2D p;
    fn_710007b430(&p, &reinterpret_cast<const CVector3D&>(at));
    fn_7100286920(query, &p, 0xffff, 0xff);
}

static inline void SetGoal_l63b7ac(UnkNavQuery* query, const CVector3D* goal) {
    CVector2D p;
    fn_710007b430(&p, goal);
    fn_7100286964(query, &p, 0xffff, nullptr);
}

bool fn_710063b7ac(UnkPathTester_l63b7ac* self, const CVector3D* goal, UnkActor* from, UnkPath_l63b7ac* path) {
    UnkGameManagerSub_0x608* sub = g_unk_7101d47310->field_0x608;
    if (!sub)
        return false;
    UnkTree* tree = static_cast<UnkTree*>(sub->field_0x820);
    if (!tree)
        return false;

    UnkNavQueryStorage_l63b7ac query;
    InitNavQueryFromActor(reinterpret_cast<UnkStruct_7100286798*>(&query),
                          reinterpret_cast<UnkActor_7100286798*>(from));
    SetStart_l63b7ac(query.Get(), Translation_l63b7ac(from));
    SetGoal_l63b7ac(query.Get(), goal);
    if (!fn_7100ebfa6c(NavManager_l63b7ac(), query.Get(), path))
        return false;

    const u32 mask = self->component->owner->movement->mask;
    const UnkMatrix44_7100078c9c transform = BuildTranslationMatrixFromVec3(Translation_l63b7ac(from));
    UnkShape* shape = fn_7100976588(reinterpret_cast<UnkFlagged*>(self->component->owner->movement));
    UnkOverlapQuery_l63b7ac overlap(Translation_l63b7ac(from));
    if (QueryCollisionTreeForTransformedShapeOverlaps(tree, mask, reinterpret_cast<UnkShape*>(shape->field_0x158),
                                                      reinterpret_cast<const UnkMtx44*>(&transform), &overlap, 0)) {
        UnkHitComponent_l63b7ac* component = overlap.hit.object.ptr->node->component;
        if (component && fn_710009d50c(component->refl_GetDynamicClass(), fn_710085fc44()) &&
            component->owner->field_0x200)
            return true;
    }

    UnkRoute_l63b7ac* route = path->GetRoute(0);
    UnkTileOutline outline;
    // The first point is where the actor stands.
    AddPoint_l63b7ac(outline, UnkFlatPoint_l63b7ac(Translation_l63b7ac(from)));
    for (u32 i = 0; i < route->GetCount(); ++i)
        AddPoint_l63b7ac(outline, UnkFlatPoint_l63b7ac(*route->GetPoint(i)->GetPosition()));
    UnkPolygonShape_l63b7ac polygon;
    fn_7100d62d40(reinterpret_cast<UnkTileOutlines*>(&polygon), &outline);

    UnkShape* target = fn_7100976588(reinterpret_cast<UnkFlagged*>(fn_7100d7c990(from)->field_0x200));
    if (!target)
        return true;
    auto* geometry = target->field_0x158;
    if (!geometry)
        return true;
    UnkShapeTester_A5_b68* tester = Tester_l63b7ac();
    UnkColliderResult result =
        fn_7100d51368(tester, &polygon, const_cast<base::math::Matrix44*>(&g_unk_7101a1a680), geometry,
                      fn_7100d36a2c(target), nullptr, 0);
    return !(result.bits & 1);
}
