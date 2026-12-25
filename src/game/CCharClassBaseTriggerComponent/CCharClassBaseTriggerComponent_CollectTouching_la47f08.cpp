// CCharClassBaseTriggerComponent unit (tools/tu_map.py unit 1562): collects what touches the trigger. Without the
// world flag only the player is tested; with it, every entity of the scene.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAbilityGhostAura.h"
#include "game/CCollisionComponent.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU2509.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU365.h"
#include "game/logic/collision/CCollider.h"
#include "game/logic/collision/UnkColliderResult.h"
#include "types.h"

struct UnkCollisionShape_l864374;
struct UnkCollisionRecord_l864374 {
    u8 unk_0x0[0x18];
    bool dirty;  // 0x18
    u8 unk_0x19[0xf];
    UnkCollisionShape_l864374* object;  // 0x28
};
struct UnkCollisionContainer_l864374;

// The records fn_7100864374 fills (a shared scratch vector).
extern base::global::CRntVector<UnkCollisionRecord_l864374*> g_unk_717274ac30;

struct UnkSonarBounds_la0fbd8 {
    f32 min_x, min_y;
    f32 max_x, max_y;

    UnkSonarBounds_la0fbd8(const UnkSonarBounds_la0fbd8& o)
        : min_x(o.min_x), min_y(o.min_y), max_x(o.max_x), max_y(o.max_y) {}
};
// The box of the object's shapes in a mask (fn_71008653c0: on one layer).
UnkSonarBounds_la0fbd8 fn_7100865548(void* object, s32 mask, u32 flags);

// The contact a shape test reports (vtable g_unk_7101a22c60).
struct UnkTriggerContact_la47f08 {
    void** vtable;
    s32 field_0x8;
    base::math::CVector2D point;  // 0xc
    f32 depth;                    // 0x14
    u32 field_0x18;
    u32 field_0x1c;
    u32 field_0x20;
    u32 field_0x24;
    u32 field_0x28;
    u32 field_0x2c;
    u32 field_0x30;
    u32 field_0x34;

    UnkTriggerContact_la47f08()
        : vtable(g_unk_7101a22c60 + 2), field_0x8(-1), point{}, depth(0.0f), field_0x18(0), field_0x1c(0), field_0x20(0),
          field_0x24(0), field_0x28(0), field_0x2c(0), field_0x30(0), field_0x34(0) {}
};

struct UnkTriggerBox_la47f08 {
    f32 min_x;
    f32 min_y;
    f32 max_x;
    f32 max_y;
};

static inline bool Overlaps(const UnkTriggerBox_la47f08& a, const UnkTriggerBox_la47f08& b) {
    if (!(b.max_x >= a.min_x))
        return false;
    f32 top = b.max_y;
    f32 left = b.min_x;
    f32 bottom = b.min_y;
    return (bottom <= a.max_y) & ((top >= a.min_y) & (left <= a.max_x));
}

// The two answers of a shape test, as the bits of its result.
struct UnkTriggerHit_la47f08 {
    bool hit : 1;
    bool stop : 1;
};

static inline bool IsHit(const UnkColliderResult& result) {
    return reinterpret_cast<const UnkTriggerHit_la47f08&>(result).hit;
}

// A shape with its bounding box, brought up to date (vf_0x98) when it is stale.
struct UnkTriggerShape_la47f08 {
    void** vtable;
    u8 pad_0x8[0x38];
    UnkTriggerBox_la47f08 box;  // 0x40
    u8 pad_0x50[0x10];
    bool stale;  // 0x60
    u8 pad_0x61[0xf7];
    void* owner;  // 0x158

    u32 Mask() { return reinterpret_cast<u32 (*)(UnkTriggerShape_la47f08*)>(vtable[0x58 / 8])(this); }

    const UnkTriggerBox_la47f08& Bounds() {
        if (stale)
            reinterpret_cast<void (*)(UnkTriggerShape_la47f08*)>(vtable[0x98 / 8])(this);
        return box;
    }
};
static_assert(__builtin_offsetof(UnkTriggerShape_la47f08, owner) == 0x158, "layout");

// An entity as seen here.
struct UnkTriggerEntity_la47f08 {
    virtual const base::reflection::CClass* vf_0x0();
    u8 pad_0x8[0x1a0];
    void* field_0x1a8;
    bool field_0x1b0;
    u8 pad_0x1b1[3];
    bool field_0x1b4;
    u8 pad_0x1b5[0x2a0 - 0x1b5];
    UnkCollisionContainer_l864374* collision;  // 0x2a0
};
static_assert(__builtin_offsetof(UnkTriggerEntity_la47f08, collision) == 0x2a0, "layout");

struct UnkTriggerNode_la47f08 {
    UnkTriggerEntity_la47f08* entity;
    UnkTriggerNode_la47f08* next;
};

struct UnkTriggerScene_la47f08 {
    u8 pad_0x0[0x2b0];
    UnkTriggerNode_la47f08* entities;  // 0x2b0
};

// Something that was hit, with where.
struct UnkTriggerOverlap_la47f08 {
    void* entity;
    base::math::CVector2D point;
    f32 depth;
};

struct UnkTriggerPointOverlap_la47f08 {
    void* entity;
    base::math::Vector3 point;

    UnkTriggerPointOverlap_la47f08() : point(0.0f, 0.0f, 0.0f) {}
};

struct __attribute__((packed, aligned(4))) UnkTriggerOverlapList_la47f08 {
    u32 count;
    u8 storage[32 * sizeof(UnkTriggerOverlap_la47f08)];

    UnkTriggerOverlap_la47f08* items() { return reinterpret_cast<UnkTriggerOverlap_la47f08*>(storage); }

    void Push(void* entity, const base::math::CVector2D& point, const f32& depth) {
        UnkTriggerOverlap_la47f08 overlap = {entity, point, depth};
        items()[count] = overlap;
        ++count;
    }

    void Push(const UnkTriggerPointOverlap_la47f08& overlap) {
        items()[count].entity = overlap.entity;
        items()[count].point.x = overlap.point.x;
        items()[count].point.y = overlap.point.y;
        items()[count].depth = overlap.point.z;
        ++count;
    }
};

struct UnkTrigger_la47f08 {
    void** vtable;
    u8 pad_0x8[0x80];
    UnkTriggerShape_la47f08* collider;  // 0x88
    u8 pad_0x90[8];
    u32 layer;  // 0x98
    u8 pad_0x9c[0x9bc - 0x9c];
    bool world;  // 0x9bc

    // The point of the named locator, if the trigger has one (vtable slot 0x188).
    bool GetPoint(const base::global::CStrId& name, base::math::Vector3* out) {
        return reinterpret_cast<bool (*)(UnkTrigger_la47f08*, const base::global::CStrId&, base::math::Vector3*)>(
            vtable[0x188 / 8])(this, name, out);
    }
    // Whether the entity may trigger it.
    bool Accepts(UnkTriggerEntity_la47f08* entity) {
        return reinterpret_cast<bool (*)(UnkTrigger_la47f08*, UnkTriggerEntity_la47f08*)>(vtable[0x1d0 / 8])(this,
                                                                                                         entity);
    }
};
static_assert(__builtin_offsetof(UnkTrigger_la47f08, world) == 0x9bc, "layout");

static inline UnkShapeTester_A5_b68* Tester() {
    UnkShapeTester_A5_b68* t = g_unk_71726a47a0;
    if (!t) {
        t = static_cast<UnkShapeTester_A5_b68*>(AllocateObject(8, 0x3f));
        fn_7100d5134c(t);
        g_unk_71726a47a0 = t;
    }
    return t;
}

static inline base::math::Matrix44 Transform(UnkTriggerShape_la47f08* shape) {
    return fn_7100d36a2c(reinterpret_cast<UnkShape*>(shape));
}

// The shape test with both transforms given as matrices.
static inline UnkColliderResult TestShapes(UnkShapeTester_A5_b68* tester, void* owner,
                                           const base::math::Matrix44& transform, void* other,
                                           const base::math::Matrix44& other_transform,
                                           UnkTriggerContact_la47f08* contact) {
    return fn_7100d51368(tester, owner, const_cast<base::math::Matrix44*>(&transform), other, other_transform,
                         reinterpret_cast<UnkShapeFilter_ovb0107*>(contact), 0);
}

// The entity's shapes that share a bit with `mask`, left in the scratch vector.
static inline void CollectShapes(UnkCollisionContainer_l864374* collision, u32 mask) {
    g_unk_717274ac30.Clear();
    fn_7100864374(collision, mask, &g_unk_717274ac30, false);
}

// The player, where one of its shapes in the trigger's mask touches it; without a mask, at the trigger's point.
static inline void CollectPlayer(UnkTrigger_la47f08* self, UnkTriggerEntity_la47f08* player,
                                 UnkTriggerOverlapList_la47f08* out) {
    u32 mask = self->collider->Mask();
    if (mask != 0) {
        CollectShapes(player->collision, mask);
        for (UnkCollisionRecord_l864374** it = g_unk_717274ac30.begin(); it != g_unk_717274ac30.end(); ++it) {
            UnkTriggerShape_la47f08* other = reinterpret_cast<UnkTriggerShape_la47f08*>((*it)->object);
            UnkTriggerBox_la47f08 a = self->collider->Bounds();
            if (!Overlaps(a, other->Bounds()))
                continue;
            UnkTriggerContact_la47f08 contact;
            UnkShapeTester_A5_b68* tester = Tester();
            UnkColliderResult result = TestShapes(tester, self->collider->owner, Transform(self->collider), other->owner,
                                                  Transform(other), &contact);
            if (IsHit(result)) {
                out->Push(player, contact.point, contact.depth);
                return;
            }
        }
    } else {
        UnkTriggerPointOverlap_la47f08 overlap;
        if (!self->GetPoint(g_empty_str_id, &overlap.point))
            return;
        overlap.entity = player;
        out->Push(overlap);
    }
}

// The same for the player met among the scene's entities.
static inline void CollectPlayerInScene(UnkTrigger_la47f08* self, UnkTriggerEntity_la47f08* player,
                                 UnkTriggerOverlapList_la47f08* out) {
    u32 mask = self->collider->Mask();
    if (mask != 0) {
        CollectShapes(player->collision, mask);
        for (UnkCollisionRecord_l864374** it = g_unk_717274ac30.begin(); it != g_unk_717274ac30.end(); ++it) {
            UnkTriggerShape_la47f08* other = reinterpret_cast<UnkTriggerShape_la47f08*>((*it)->object);
            UnkTriggerBox_la47f08 a = self->collider->Bounds();
            if (!Overlaps(a, other->Bounds()))
                continue;
            UnkTriggerContact_la47f08 contact;
            UnkShapeTester_A5_b68* tester = Tester();
            UnkColliderResult result = TestShapes(tester, self->collider->owner, Transform(self->collider), other->owner,
                                                  Transform(other), &contact);
            if (IsHit(result)) {
                out->Push(player, contact.point, contact.depth);
                return;
            }
        }
    } else {
        UnkTriggerPointOverlap_la47f08 overlap;
        if (!self->GetPoint(g_empty_str_id, &overlap.point))
            return;
        overlap.entity = player;
        out->Push(overlap);
    }
}

// The entity, where one of its shapes in `mask` touches the trigger.
static inline void CollectEntity(UnkTrigger_la47f08* self, UnkTriggerEntity_la47f08* entity,
                                UnkCollisionContainer_l864374* collision, u32 mask,
                                UnkTriggerOverlapList_la47f08* out) {
    CollectShapes(collision, mask);
    for (UnkCollisionRecord_l864374** it = g_unk_717274ac30.begin(); it != g_unk_717274ac30.end(); ++it) {
        UnkTriggerShape_la47f08* other = reinterpret_cast<UnkTriggerShape_la47f08*>((*it)->object);
        UnkTriggerBox_la47f08 a = self->collider->Bounds();
        if (!Overlaps(a, other->Bounds()))
            continue;
        UnkTriggerContact_la47f08 contact;
        UnkShapeTester_A5_b68* tester = Tester();
        UnkColliderResult result = TestShapes(tester, self->collider->owner, Transform(self->collider), other->owner,
                                              Transform(other), &contact);
        if (IsHit(result)) {
            out->Push(entity, contact.point, contact.depth);
            return;
        }
    }
}

// The box of the entity's shapes on the trigger's layer, which `mask` becomes, or of those in `mask` when the layer
// has none.
static inline UnkTriggerBox_la47f08 EntityBounds(UnkTrigger_la47f08* self, UnkCollisionContainer_l864374* collision,
                                                 u32& mask) {
    if (self->layer != 0) {
        UnkSonarBounds_la0fbd8 box = fn_71008653c0(collision, self->layer, 0);
        if (box.max_x >= box.min_x && box.max_y >= box.min_y) {
            mask = self->layer;
            return {box.min_x, box.min_y, box.max_x, box.max_y};
        }
    }
    UnkSonarBounds_la0fbd8 box = fn_7100865548(collision, mask, 0);
    return {box.min_x, box.min_y, box.max_x, box.max_y};
}

static inline UnkTriggerEntity_la47f08* AsEntity(UnkTriggerEntity_la47f08* object) {
    return fn_710009d50c(object->vf_0x0(), fn_7100d70c20()) ? object : nullptr;
}

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_7100a47f08(UnkTrigger_la47f08* self, UnkTriggerOverlapList_la47f08* out) {
    if (!self->collider)
        return;
    if (!self->world) {
        auto* player = reinterpret_cast<UnkTriggerEntity_la47f08*>(fn_7100dec788(g_unk_7101d47310));
        if (player)
            CollectPlayer(self, player, out);
        return;
    }

    auto* scene = reinterpret_cast<UnkTriggerScene_la47f08*>(g_unk_7101d47310->field_0x608);
    auto* player = reinterpret_cast<UnkTriggerEntity_la47f08*>(fn_7100dec788(g_unk_7101d47310));
    for (UnkTriggerNode_la47f08* node = scene->entities; node; node = node->next) {
        if (!node->entity)
            continue;
        UnkTriggerEntity_la47f08* entity = AsEntity(node->entity);
        if (entity && entity == player) {
            CollectPlayerInScene(self, player, out);
            continue;
        }
        if (!entity || !entity->field_0x1b4)
            continue;
        if (entity->field_0x1b0 && !entity->field_0x1a8)
            continue;
        UnkCollisionContainer_l864374* collision = entity->collision;
        if (!collision || !self->Accepts(entity))
            continue;
        u32 mask = self->collider->Mask() ? self->collider->Mask() : 0x7fffffff;
        UnkTriggerBox_la47f08 box = EntityBounds(self, collision, mask);
        const UnkTriggerBox_la47f08& own = self->collider->Bounds();
        if (box.max_x >= own.min_x && box.min_y <= own.max_y && box.max_y >= own.min_y && box.min_x <= own.max_x)
            CollectEntity(self, entity, collision, mask, out);
    }
}
