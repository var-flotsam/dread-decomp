// CCharClassEventScenarioComponent's unit (tools/tu_map.py unit 1251): whether the scenario's shape (+0xf8)
// touches the named collision object of any actor in the manager's list, when the check is enabled. The boxes
// are compared first, then the shapes are tested with the shape tester. Names and layouts are placeholders.
#include "base/UnkAtExit.h"
#include "base/global/CStrId.h"
#include "base/math/Matrix44.h"
#include "game/CAbilityGhostAura.h"
#include "game/UnkActor.h"
#include "game/UnkCollisionRecord.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkManager_71726af468.h"
#include "game/UnkTU2509.h"
#include "game/UnkTU365.h"
#include "game/logic/collision/CCollider.h"
#include "game/logic/collision/UnkColliderResult.h"
#include "types.h"

using base::global::CStrId;

// The contact a shape test reports (vtable g_unk_7101a22c60).
struct UnkScenarioContact_l7e3f6c {
    void** vtable;
    s32 field_0x8;
    f32 point[3];  // 0xc
    u32 field_0x18;
    u32 field_0x1c;
    u32 field_0x20;
    u32 field_0x24;
    u32 field_0x28;
    u32 field_0x2c;
    u32 field_0x30;
    u32 field_0x34;

    UnkScenarioContact_l7e3f6c()
        : vtable(g_unk_7101a22c60 + 2), field_0x8(-1), point{}, field_0x18(0), field_0x1c(0), field_0x20(0),
          field_0x24(0), field_0x28(0), field_0x2c(0), field_0x30(0), field_0x34(0) {}
};

struct UnkScenarioBox_l7e3f6c {
    f32 min_x;
    f32 min_y;
    f32 max_x;
    f32 max_y;
};

// A shape with its bounding box, brought up to date (vf_0x98) when it is stale.
struct UnkScenarioShape_l7e3f6c {
    void** vtable;
    u8 pad_0x8[0x38];
    UnkScenarioBox_l7e3f6c box;  // 0x40
    u8 pad_0x50[0x10];
    bool stale;  // 0x60
    u8 pad_0x61[0xf7];
    void* owner;  // 0x158

    const UnkScenarioBox_l7e3f6c& Bounds() {
        if (stale)
            reinterpret_cast<void (*)(UnkScenarioShape_l7e3f6c*)>(vtable[0x98 / 8])(this);
        return box;
    }
};
static_assert(__builtin_offsetof(UnkScenarioShape_l7e3f6c, owner) == 0x158, "layout");

static inline bool Overlaps(const UnkScenarioBox_l7e3f6c& a, const UnkScenarioBox_l7e3f6c& b) {
    return b.max_x >= a.min_x && ((b.min_y <= a.max_y) & (b.max_y >= a.min_y) & (b.min_x <= a.max_x));
}

struct UnkActorNode_l7e3f6c {
    UnkActor* actor;
    UnkActorNode_l7e3f6c* next;
};

// The manager's list of actors at +0x20.
struct UnkManagerView_l7e3f6c {
    u8 pad_0x0[0x20];
    UnkActorNode_l7e3f6c* actors;  // 0x20
};

// The id table's id at +0xa88, which the table's header has no member for.
struct UnkIdTableView_l7e3f6c {
    u8 pad_0x0[0xa88];
    CStrId field_0xa88;
};

struct UnkScenarioComponent_l7e3f6c {
    u8 pad_0x0[0xf8];
    UnkScenarioShape_l7e3f6c* shape;  // 0xf8
    u8 pad_0x100[0xea];
    bool check_actors;  // 0x1ea
};
static_assert(__builtin_offsetof(UnkScenarioComponent_l7e3f6c, check_actors) == 0x1ea, "layout");

inline const CStrId& ShapeId_l7e3f6c() {
    static UnkGameManagerIdTable s_table asm("g_unk_7101d552d0");
    return reinterpret_cast<UnkIdTableView_l7e3f6c*>(&s_table)->field_0xa88;
}

static inline UnkManager_71726af468* GetManager() {
    if (!g_unk_71726af468) {
        UnkManager_71726af468* m = static_cast<UnkManager_71726af468*>(AllocateObject(0x2610, 0x3f));
        fn_7100da7e2c(m);
        g_unk_71726af468 = m;
    }
    return g_unk_71726af468;
}

static inline UnkShapeTester_A5_b68* Tester() {
    if (!g_unk_71726a47a0) {
        UnkShapeTester_A5_b68* t = static_cast<UnkShapeTester_A5_b68*>(AllocateObject(8, 0x3f));
        fn_7100d5134c(t);
        g_unk_71726a47a0 = t;
    }
    return g_unk_71726a47a0;
}

static inline base::math::Matrix44 Transform(UnkScenarioShape_l7e3f6c* shape) {
    return fn_7100d36a2c(reinterpret_cast<UnkShape*>(shape));
}

// The shape test with both transforms given as matrices.
static inline UnkColliderResult TestShapes(UnkShapeTester_A5_b68* tester, void* owner,
                                           const base::math::Matrix44& transform, void* other,
                                           const base::math::Matrix44& other_transform,
                                           UnkScenarioContact_l7e3f6c* contact) {
    return fn_7100d51368(tester, owner, const_cast<base::math::Matrix44*>(&transform), other, other_transform,
                         reinterpret_cast<UnkShapeFilter_ovb0107*>(contact), 0);
}

// Whether the actor has an AI component and a collision container.
static inline bool HasCollision(const UnkActor& actor) {
    return actor.field_0x240 && actor.field_0x2a0;
}

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
bool fn_71007e3f6c(UnkScenarioComponent_l7e3f6c* self) {
    if (!self->check_actors)
        return false;
    UnkManagerView_l7e3f6c* manager = reinterpret_cast<UnkManagerView_l7e3f6c*>(GetManager());
    for (UnkActorNode_l7e3f6c* node = manager->actors; node; node = node->next) {
        UnkActor* actor = node->actor;
        if (!HasCollision(*actor))
            continue;
        UnkScenarioShape_l7e3f6c* other =
            reinterpret_cast<UnkScenarioShape_l7e3f6c*>(fn_7100864194(actor->field_0x2a0, &ShapeId_l7e3f6c()));
        if (!other)
            continue;
        UnkScenarioBox_l7e3f6c a = self->shape->Bounds();
        if (!Overlaps(a, other->Bounds()))
            continue;
        UnkScenarioContact_l7e3f6c contact;
        UnkShapeTester_A5_b68* tester = Tester();
        UnkColliderResult result =
            TestShapes(tester, self->shape->owner, Transform(self->shape), other->owner, Transform(other), &contact);
        if (result.bits & 1)
            return true;
    }
    return false;
}
