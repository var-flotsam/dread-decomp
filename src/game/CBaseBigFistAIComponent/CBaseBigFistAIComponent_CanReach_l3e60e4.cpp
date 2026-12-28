// CBaseBigFistAIComponent's unit (tools/tu_map.py unit 591): whether an attack would reach the target. Builds the
// attack's outline ahead of the owner, makes a collision shape of it and asks the collision tree whether the first
// thing it touches, seen from the outline's far corner, is the target's collision component.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/RefCounted.h"
#include "base/global/CRntVector.h"
#include "base/math/CVector.h"
#include "base/math/Vector3.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "base/spatial/UnkPolygon2D.h"
#include "game/CEnemyMovement.h"
#include "game/UnkActor.h"
#include "game/UnkGameManager.h"
#include "game/UnkMatrix44_7100078c9c.h"
#include "game/UnkTU108.h"
#include "game/UnkTU2510.h"
#include "game/UnkTU365.h"
#include "game/UnkTileOutline.h"
#include "game/UnkXformNode.h"
#include "game/logic/collision/CPolygonCollectionShape.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;
using base::math::Vector3;
using base::reflection::ReflectedObject;

// A point in the plane, copied component by component.
struct UnkPlanePoint_l3e60e4 {
    f32 x;
    f32 y;

    // The projection of a point in space.
    explicit UnkPlanePoint_l3e60e4(const Vector3& v) {
        fn_710007b430(reinterpret_cast<CVector2D*>(this), reinterpret_cast<const CVector3D*>(&v));
    }
    UnkPlanePoint_l3e60e4& operator=(const UnkPlanePoint_l3e60e4& o) {
        x = o.x;
        y = o.y;
        return *this;
    }
};

struct UnkBigFistMovement_l3e60e4 {
    u8 pad_0x0[0x974];
    UnkPlanePoint_l3e60e4 destination;  // 0x974
};

struct UnkBigFistOwner_l3e60e4 {
    u8 pad_0x0[0x38];
    Transform xform;  // 0x38
    u8 pad_0x94[0x218 - 0x94];
    UnkBigFistMovement_l3e60e4* movement;  // 0x218
};
static_assert(__builtin_offsetof(UnkBigFistOwner_l3e60e4, movement) == 0x218, "layout");

struct UnkBigFistAI_l3e60e4 {
    void** vtable;
    u8 pad_0x8[0x28];
    UnkBigFistOwner_l3e60e4* owner;  // 0x30
};

// Builds the attack's outline at `position`, facing along `angle`.
void fn_71003e69e4(UnkBigFistAI_l3e60e4* self, f32 a, f32 b, f32 c, const UnkPlanePoint_l3e60e4* position,
                   const Vector3* angle, UnkTileOutline* outline);

// A collision shape made of polygons.
struct UnkOutlineShape_l3e60e4 {
    u8 pad_0x0[0x98];
    bool field_0x98;  // set once the outlines changed
    u8 pad_0x99[0x87];

    UnkOutlineShape_l3e60e4() { fn_7100d62b04(this); }
    ~UnkOutlineShape_l3e60e4() { fn_7100d62bd8(this); }

    void Add(UnkTileOutline* outline) {
        fn_7100d62d40(reinterpret_cast<UnkTileOutlines*>(this), outline);
        field_0x98 = true;
    }
};
static_assert(sizeof(UnkOutlineShape_l3e60e4) == 0x120, "layout");

// ---- the collision-tree query ----

// The collider a hit names, and the component it belongs to.
struct UnkHitCollider_l3e60e4 {
    u8 pad_0x0[0x10];
    ReflectedObject* component;  // 0x10
};

struct UnkHitObject_l3e60e4 : base::RefCounted {
    UnkHitCollider_l3e60e4* collider;  // 0x10
};
static_assert(sizeof(UnkHitObject_l3e60e4) == 0x18, "layout");

struct UnkHitRef_l3e60e4 {
    UnkHitObject_l3e60e4* ptr;

    UnkHitRef_l3e60e4() : ptr(nullptr) {}
    ~UnkHitRef_l3e60e4() {
        if (UnkHitObject_l3e60e4* p = ptr) {
            if (--p->ref_count == 0)
                p->Delete();
        }
    }
};

struct UnkHit_l3e60e4 {
    UnkHitRef_l3e60e4 object;
    UnkHitRef_l3e60e4 field_0x8;
    s32 id;
    Vector3 point;
    Vector3 field_0x20;
    Vector3 normal;
    u32 field_0x38;
    u32 flags;
    u32 field_0x40;

    UnkHit_l3e60e4()
        : id(-1), point(0.0f, 0.0f, 0.0f), field_0x20(0.0f, 0.0f, 0.0f), normal(0.0f, 0.0f, 0.0f), field_0x38(0),
          flags(0), field_0x40(0) {}
};

// Keeps the hit nearest to an origin.
struct UnkNearestQuery_l3e60e4 {
    void** vtable;
    UnkHit_l3e60e4 hit;
    bool field_0x50;
    u32 field_0x54;
    CVector3D origin;
    u64 field_0x68;

    explicit UnkNearestQuery_l3e60e4(const CVector3D& o) {
        vtable = g_unk_7101a20fa8 + 2;
        field_0x50 = false;
        origin.x = o.x;
        origin.y = o.y;
        origin.z = o.z;
        field_0x68 = 0;
    }
    ~UnkNearestQuery_l3e60e4() { vtable = g_unk_7101a20ed8 + 2; }
};

// ---- helpers ----

// An open outline has one edge fewer than points.
static inline u32 EdgeCount(const UnkPolygon2D* polygon) {
    return polygon->count - (!polygon->closed & (polygon->count != 0));
}

// The polygon's bounds, brought up to date first.
static inline const CVector2D& Min(UnkPolygon2D* polygon) {
    if (polygon->box_dirty)
        fn_7100119b88(polygon);
    return polygon->box_min;
}
static inline const CVector2D& Max(UnkPolygon2D* polygon) {
    if (polygon->box_dirty)
        fn_7100119b88(polygon);
    return polygon->box_max;
}

// The collision component of the collider the hit names, if any.
static inline bool IsHitOn(const UnkHit_l3e60e4& hit, const void* collision) {
    const UnkHitObject_l3e60e4* object = hit.object.ptr;
    if (!object || !object->collider)
        return false;
    ReflectedObject* component = object->collider->component;
    if (component)
        component = fn_710009d50c(component->refl_GetDynamicClass(), fn_710085fc44()) ? component : nullptr;
    return component == collision;
}

bool fn_71003e60e4(UnkBigFistAI_l3e60e4* self, f32 a, f32 b, f32 c) {
    UnkTileOutline outline;
    UnkPlanePoint_l3e60e4 position(self->owner->xform.GetTranslation());
    UnkBigFistMovement_l3e60e4* movement = self->owner->movement;
    if (movement && fn_71010cc3a4(movement) == 1)
        position = movement->destination;
    {
        const Vector3 angle = self->owner->xform.GetAngle();
        fn_71003e69e4(self, a, b, c, &position, &angle, &outline);
    }

    UnkOutlineShape_l3e60e4 shape;
    shape.Add(&outline);

    UnkGameManagerSub_0x608* scene = g_unk_7101d47310->field_0x608;
    UnkTree* tree = scene ? static_cast<UnkTree*>(scene->field_0x820) : nullptr;
    UnkActor* target = fn_7100d7c990(reinterpret_cast<UnkActor*>(self->owner));
    bool reaches = false;
    if (target) {
        UnkCollisionContainer* collision = target->field_0x2a0;
        UnkPolygon2D* polygon = reinterpret_cast<UnkPolygon2D*>(&outline);
        if (tree && collision && EdgeCount(polygon) != 0) {
            // The outline's top corner behind the owner.
            UnkPlanePoint_l3e60e4 corner(self->owner->xform.GetTranslation());
            if (self->owner->xform.GetAngle().y > 0.0f)
                corner.x = Min(polygon).x;
            else
                corner.x = Max(polygon).x;
            corner.y = Max(polygon).y;

            UnkNearestQuery_l3e60e4 query(CVector3D{corner.x, corner.y, 0.0f});
            UnkMatrix44_7100078c9c identity = {};
            identity.m[15] = 1.0f;
            identity.m[10] = 1.0f;
            identity.m[5] = 1.0f;
            identity.m[0] = 1.0f;
            if (QueryCollisionTreeForTransformedShapeOverlaps(tree, 0x80429, reinterpret_cast<UnkShape*>(&shape),
                                                              reinterpret_cast<const UnkMtx44*>(&identity), &query, 0))
                reaches = IsHitOn(query.hit, collision);
        }
    }
    return reaches;
}
