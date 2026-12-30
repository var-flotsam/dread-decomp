// CColliderTriggerComponent's unit (tools/tu_map.py unit 1564): lists what the trigger's shape (+0x58) overlaps,
// through the collision tree or against the player's shapes only.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/AppendPoint_7100a47f08.h"
#include "game/CCollisionComponent.h"
#include "game/CDroppableComponent.h"
#include "game/UnkBvhBox.h"
#include "game/UnkCollider.h"
#include "game/UnkColliderBounds_7100a47f08.h"
#include "game/UnkCollisionRecordView.h"
#include "game/UnkGameManager.h"
#include "game/UnkScenarioContact_l7e3db8.h"
#include "game/UnkShapeTestResult.h"
#include "game/UnkTU2509.h"
#include "game/UnkTU2510.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU365.h"
#include "game/UnkTriggerPointEntry.h"
#include "game/logic/collision/CCollider.h"
#include "game/logic/collision/UnkColliderResult.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

struct UnkCollisionContainer_l864374;

// The records fn_7100864374 fills (a shared scratch vector).
extern base::global::CRntVector<UnkCollisionRecord_l864374*> g_unk_717274b2e8;
extern void* g_unk_7101a8f230[];

static inline bool Overlaps(const UnkBvhBox& a, const UnkCollider& b) {
    if (!(b.maxX >= a.minX))
        return false;
    f32 top = b.maxY;
    f32 left = b.minX;
    f32 bottom = b.minY;
    return (bottom <= a.maxY) & ((top >= a.minY) & (left <= a.maxX));
}

static inline bool IsHit(const UnkColliderResult& result) {
    return reinterpret_cast<const UnkShapeTestResult&>(result).hit;
}

// The player as seen here.
struct UnkTriggerPlayer_la4bd54 {
    u8 pad_0x0[0x1a8];
    void* body;  // 0x1a8
    u8 pad_0x1b0[0xf0];
    UnkCollisionContainer_l864374* collision;  // 0x2a0
};

struct UnkColliderTrigger_la4bd54 {
    void** vtable;
    u8 pad_0x8[0x48];
    u32 mask;  // 0x50
    UnkCollider* collider;  // 0x58
    u8 pad_0x60[0x1a4];
    bool use_tree;  // 0x204

    // The point of the named locator, if the trigger has one (vtable slot 0x178).
    bool GetPoint(const base::global::CStrId& name, base::math::Vector3* out) {
        return reinterpret_cast<bool (*)(UnkColliderTrigger_la4bd54*, const base::global::CStrId&,
                                         base::math::Vector3*)>(vtable[0x178 / 8])(this, name, out);
    }
};

// The hits of a tree query: up to 32 records of 0x48 bytes after the count, each starting with
// two reference-counted pointers. The first leads to the entity hit.
struct UnkTriggerHitOwner_la4bd54 {
    u8 pad_0x0[0x10];
    base::reflection::ReflectedObject* entity;  // 0x10
};

struct UnkTriggerHitShape_la4bd54 : UnkRefObject {
    UnkTriggerHitOwner_la4bd54* owner;  // 0x10
};

struct __attribute__((packed)) UnkTriggerHitRecord_la4bd54 {
    UnkTriggerHitShape_la4bd54* shape;
    UnkRefObject* field_0x8;
    u32 field_0x10;
    base::math::CVector2D point;  // 0x14
    f32 depth;                    // 0x1c
    u8 pad_0x20[0x28];
};
static_assert(sizeof(UnkTriggerHitRecord_la4bd54) == 0x48, "record");

static inline void ReleaseRef(UnkRefObject* p) {
    if (p && --p->ref_count == 0)
        p->vf_0x10();
}

struct __attribute__((packed)) UnkTriggerHitList_la4bd54 {
    void** vtable;
    u32 count;
    u8 storage[32 * sizeof(UnkTriggerHitRecord_la4bd54)];

    UnkTriggerHitRecord_la4bd54* begin() { return reinterpret_cast<UnkTriggerHitRecord_la4bd54*>(storage); }
    UnkTriggerHitRecord_la4bd54* end() { return begin() + count; }

    UnkTriggerHitList_la4bd54() {
        count = 0;
        vtable = g_unk_7101a8f230 + 2;
    }
    ~UnkTriggerHitList_la4bd54() {
        vtable = g_unk_7101a70eb0 + 2;
        for (u64 i = 0; i < count; i++) {
            ReleaseRef(begin()[i].field_0x8);
            ReleaseRef(begin()[i].shape);
        }
    }
};

static inline UnkShapeTester_A5_b68* Tester() {
    UnkShapeTester_A5_b68* t = g_unk_71726a47a0;
    if (!t) {
        t = static_cast<UnkShapeTester_A5_b68*>(AllocateObject(8, 0x3f));
        fn_7100d5134c(t);
        g_unk_71726a47a0 = t;
    }
    return t;
}

static inline base::math::Matrix44 Transform(UnkCollider* shape) {
    return fn_7100d36a2c(reinterpret_cast<UnkShape*>(shape));
}

// The shape test with both transforms given as matrices.
static inline UnkColliderResult TestShapes(UnkShapeTester_A5_b68* tester, void* owner,
                                           const base::math::Matrix44& transform, void* other,
                                           const base::math::Matrix44& other_transform,
                                           UnkScenarioContact_l7e3db8* contact) {
    return fn_7100d51368(tester, owner, const_cast<base::math::Matrix44*>(&transform), other, other_transform,
                         reinterpret_cast<UnkShapeFilter_ovb0107*>(contact), 0);
}

// The player's shapes that share a bit with `mask`, left in the scratch vector.
static inline void CollectShapes(UnkCollisionContainer_l864374* collision, u32 mask) {
    g_unk_717274b2e8.Clear();
    fn_7100864374(collision, mask, &g_unk_717274b2e8, false);
}

// The entities the tree finds under the trigger's shape.
static inline void CollectFromTree(UnkColliderTrigger_la4bd54* self, UnkTree* tree,
                                   base::FixedVector<UnkTriggerPointEntry, 32>* out) {
    UnkTriggerHitList_la4bd54 hits;
    if (self->mask)
        fn_7100d5bfbc(tree, self->mask, reinterpret_cast<UnkBvhCollider*>(self->collider), &hits, 0);
    for (UnkTriggerHitRecord_la4bd54* hit = hits.begin(); hit != hits.end(); ++hit) {
        base::reflection::ReflectedObject* entity = hit->shape->owner->entity;
        if (entity && fn_710009d50c(entity->refl_GetDynamicClass(), fn_7100d70c20()))
            AppendPoint_7100a47f08(out, entity, hit->point, hit->depth);
    }
}

struct UnkTriggerOverlapList_la4bd54;

void fn_7100a4bd54(UnkColliderTrigger_la4bd54* self, UnkTriggerOverlapList_la4bd54* list) {
    auto* out = reinterpret_cast<base::FixedVector<UnkTriggerPointEntry, 32>*>(list);
    if (!self->collider)
        return;
    UnkTree* tree;
    if (self->use_tree) {
        tree = g_unk_7101d47310->field_0x608
                   ? static_cast<UnkTree*>(g_unk_7101d47310->field_0x608->field_0x820)
                   : nullptr;
    } else {
        UnkTriggerPlayer_la4bd54* player =
            reinterpret_cast<UnkTriggerPlayer_la4bd54*>(fn_7100dec788(g_unk_7101d47310));
        if (!player || !player->body)
            return;
        u32 mask = CallSlot0x58(self->collider);
        if (mask != 0) {
            CollectShapes(player->collision, mask);
            for (UnkCollisionRecord_l864374** it = g_unk_717274b2e8.begin(); it != g_unk_717274b2e8.end(); ++it) {
                UnkCollider* other = reinterpret_cast<UnkCollider*>((*it)->object);
                UnkBvhBox a = BoundsOf(UnkColliderWithBounds(self->collider));
                if (!Overlaps(a, UnkColliderWithBounds(other)))
                    continue;
                UnkScenarioContact_l7e3db8 contact;
                UnkShapeTester_A5_b68* tester = Tester();
                UnkColliderResult result = TestShapes(tester, self->collider->owner, Transform(self->collider),
                                                      other->owner, Transform(other), &contact);
                if (IsHit(result)) {
                    AppendPoint_7100a47f08(out, player, base::math::CVector2D{contact.point[0], contact.point[1]},
                                           contact.point[2]);
                    return;
                }
            }
        } else {
            UnkTriggerPointEntry overlap;
            if (!self->GetPoint(g_empty_str_id, &overlap.point))
                return;
            overlap.entity = player;
            AppendPoint_7100a47f08(out, overlap);
        }
        return;
    }
    CollectFromTree(self, tree, out);
}
