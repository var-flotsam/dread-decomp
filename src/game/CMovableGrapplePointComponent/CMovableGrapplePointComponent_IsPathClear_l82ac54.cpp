// build-flags: debug-info
// CMovableGrapplePointComponent's unit: whether the owner can be pulled towards `other`: each of its "collision"
// colliders, shrunk a little, is swept that way; false if it hits something that is not one of the owner's own.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/RefCounted.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "game/CAbilityShinespark.h"
#include "game/CCollisionComponent.h"
#include "game/UnkActor.h"
#include "game/UnkBox2D.h"
#include "game/UnkCollisionRecord.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU54.h"
#include "game/logic/collision/CAABoxShape2D.h"
#include "game/logic/collision/UnkBvhTreeSweep.h"
#include "types.h"

using base::global::CStrId;
using base::math::CVector2D;

struct UnkMatrix44_7100078c9c {
    f32 m[16];
};

// A collider's shape: slot 0x18 answers its kind (4 for an axis-aligned box), with its transform at +0x8
// and, for a box, its bounds at +0xa8.
struct UnkShape_l82ac54 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual s32 vf_0x18();
    base::math::Matrix44 matrix;  // 0x8
    u8 pad_0x48[0x60];
    f32 min_x, min_y, max_x, max_y;  // 0xa8
};

// The box shape built on the stack (0xc0 bytes): slot 0x80 brings it up to date with its transform.
struct UnkBoxShape_l82ac54 {
    void** vtable;
    base::math::Matrix44 matrix;  // 0x8
    u8 pad_0x48[0x78];

    explicit UnkBoxShape_l82ac54(const UnkBox2D& box) {
        fn_7100d5e1f8(reinterpret_cast<UnkCollisionShape*>(this), &box);
    }
    ~UnkBoxShape_l82ac54() { fn_7100d5e2c8(reinterpret_cast<UnkCollisionShape*>(this)); }
    void Update() { reinterpret_cast<void (*)(UnkBoxShape_l82ac54*)>(vtable[0x80 / 8])(this); }
};
static_assert(sizeof(UnkBoxShape_l82ac54) == 0xc0, "layout");

struct UnkCollider_l82ac54 {
    u8 pad_0x0[0x158];
    UnkShape_l82ac54* shape;  // 0x158
};

struct UnkColliderEntry_l82ac54 {
    u8 pad_0x0[0x28];
    UnkCollider_l82ac54* collider;  // 0x28
};

// A hit: its entity's name (+0x20) is looked up among the owner's colliders.
struct UnkHitEntity_l82ac54 {
    u8 pad_0x0[0x20];
    CStrId name;  // 0x20
};
struct UnkHitObject_l82ac54 : base::RefCounted {
    UnkHitEntity_l82ac54* entity;  // 0x10
};

// A counted reference, released when the count drops to zero.
template <class T>
struct UnkHitRef_l82ac54 {
    T* ptr;

    ~UnkHitRef_l82ac54() {
        if (T* p = ptr) {
            if (--p->ref_count == 0)
                p->Delete();
        }
    }
};

struct UnkHit_l82ac54 {
    UnkHitRef_l82ac54<UnkHitObject_l82ac54> object;
    UnkHitRef_l82ac54<base::RefCounted> field_0x8;
    u8 pad_0x10[0x38];
};
static_assert(sizeof(UnkHit_l82ac54) == 0x48, "layout");

// The hits of a collision query: up to eight records inline after the count.
struct UnkHitList_l82ac54 {
    void** vtable;
    u32 count;
    u8 storage[8 * sizeof(UnkHit_l82ac54)];

    UnkHitList_l82ac54() {
        vtable = g_unk_7101a23478 + 2;
        count = 0;
    }
    ~UnkHitList_l82ac54() {
        vtable = g_unk_7101a23478 + 2;
        for (u64 i = 0; i < count; i++)
            begin()[i].~UnkHit_l82ac54();
    }
    UnkHit_l82ac54* begin() { return reinterpret_cast<UnkHit_l82ac54*>(storage); }
    UnkHit_l82ac54* end() { return begin() + count; }
};

struct UnkGrappleOwner_l82ac54 {
    u8 pad_0x0[0x44];
    f32 x;  // 0x44
    u8 pad_0x48[0xc];
    f32 y;  // 0x54
    u8 pad_0x58[0xc];
    f32 z;  // 0x64
    u8 pad_0x68[0x238];
    UnkCollisionContainer* collision;  // 0x2a0
};

struct UnkMovableGrapplePoint_l82ac54 {
    u8 pad_0x0[0x30];
    UnkGrappleOwner_l82ac54* owner;  // 0x30
};

// The collected colliders, freed when the list goes out of scope.
struct UnkColliderList_l82ac54 : UnkOut_71008651c8 {
    explicit UnkColliderList_l82ac54(u32 flags) : UnkOut_71008651c8(flags) {}
    ~UnkColliderList_l82ac54() { Free(); }
};

inline s32 SideOf_l82ac54(f32 v) {
    return (v > 0.0f) - (v < 0.0f);
}

inline UnkHitEntity_l82ac54* EntityOf_l82ac54(UnkHitObject_l82ac54* object) {
    return object ? object->entity : nullptr;
}

bool fn_710082ac54(UnkMovableGrapplePoint_l82ac54* self, UnkActor* other) {
    if (g_unk_7101d47310->field_0x608) {
        UnkTree* tree = static_cast<UnkTree*>(g_unk_7101d47310->field_0x608->field_0x820);
        if (tree) {
            UnkCollisionContainer* container = self->owner->collision;
            if (container) {
                UnkColliderList_l82ac54 colliders(0xf);
                {
                    CStrId name("collision", true);
                    CCollisionComponent_CollectRecordsBySecondaryId(
                        reinterpret_cast<UnkStruct_71008651c8*>(container), reinterpret_cast<void* const*>(&name),
                        &colliders);
                }
                if (colliders.count == 0)
                    return true;

                for (u64 i = 0; i < colliders.count; ++i) {
                    UnkCollider_l82ac54* collider =
                        reinterpret_cast<UnkColliderEntry_l82ac54*>(colliders.data[i])->collider;
                    if (!collider)
                        continue;

                    UnkGrappleOwner_l82ac54* owner = self->owner;
                    const base::math::Vector3 position(owner->x, owner->y, owner->z);
                    const s32 side = SideOf_l82ac54(other->field_0x44 - position.x);
                    base::math::Vector3 start(position.x + side * -5.0f, position.y, position.z);
                    const f32 distance = side * 100.0f;
                    CVector2D sweep = {distance, 0.0f};

                    UnkShape_l82ac54* source = collider->shape;
                    UnkShape_l82ac54* box_shape = source->vf_0x18() == 4 ? source : nullptr;
                    f32 center_x = (box_shape->min_x + box_shape->max_x) * 0.5f;
                    f32 center_y = (box_shape->min_y + box_shape->max_y) * 0.5f;
                    UnkBox2D box = {center_x + (box_shape->min_x - center_x) * 0.99f,
                                    center_y + (box_shape->min_y - center_y) * 0.99f,
                                    center_x + (box_shape->max_x - center_x) * 0.99f,
                                    center_y + (box_shape->max_y - center_y) * 0.99f};
                    UnkBoxShape_l82ac54 shape(box);
                    base::math::CopyMatrix(&shape.matrix, box_shape->matrix);
                    shape.Update();

                    UnkHitList_l82ac54 hits;
                    UnkMatrix44_7100078c9c at = BuildTranslationMatrixFromVec3(start);
                    if (SweepShapeAgainstCollisionTree(tree, 0x11, reinterpret_cast<UnkShape*>(&shape),
                                                       reinterpret_cast<const UnkMtx44*>(&at),
                                                       reinterpret_cast<const Vec2*>(&sweep), &hits, false)) {
                        for (UnkHit_l82ac54* it = hits.begin(); it != hits.end(); ++it) {
                            if (!fn_71008640a4(container, &EntityOf_l82ac54(it->object.ptr)->name))
                                return false;
                        }
                    }
                }
            }
        }
    }
    return true;
}
