// CCharClassEventScenarioComponent's unit (tools/tu_map.py unit 1251): whether the scenario's shape (+0xf8)
// touches the named collision object of any actor in the manager's list, when the check is enabled. The boxes
// are compared first, then the shapes are tested with the shape tester.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkAtExit.h"
#include "base/global/CStrId.h"
#include "base/math/Matrix44.h"
#include "game/UnkActor.h"
#include "game/UnkCollisionRecord.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkManager_71726af468.h"
#include "game/UnkScenarioBox_l7e3db8.h"
#include "game/UnkScenarioContact_l7e3db8.h"
#include "game/UnkScenarioShape_l7e3db8.h"
#include "game/UnkTU2509.h"
#include "game/UnkTU365.h"
#include "game/logic/collision/CCollider.h"
#include "game/logic/collision/UnkColliderResult.h"
#include "types.h"

using base::global::CStrId;

static inline bool Overlaps(const UnkScenarioBox_l7e3db8& a, const UnkScenarioBox_l7e3db8& b) {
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

struct UnkScenarioComponent_l7e3f6c {
    u8 pad_0x0[0xf8];
    // A shape with its bounding box, brought up to date (vf_0x98) when it is stale.
    UnkScenarioShape_l7e3db8* shape;  // 0xf8
    u8 pad_0x100[0xea];
    bool check_actors;  // 0x1ea
};
static_assert(__builtin_offsetof(UnkScenarioComponent_l7e3f6c, check_actors) == 0x1ea, "layout");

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

static inline base::math::Matrix44 Transform(UnkScenarioShape_l7e3db8* shape) {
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

// Whether the actor has an AI component and a collision container.
static inline bool HasCollision(const UnkActor& actor) {
    return actor.field_0x240 && actor.field_0x2a0;
}

// NON_MATCHING(minor): the same instructions in another order or with other registers; not proved under rules 13 of tools/equiv_test.py: at a call to 0x71000839a0 the two builds may differ in v0, which that callee's bound may read and its estimate does not, so the test is inconclusive.
bool fn_71007e3f6c(UnkScenarioComponent_l7e3f6c* self) {
    if (!self->check_actors)
        return false;
    UnkManagerView_l7e3f6c* manager = reinterpret_cast<UnkManagerView_l7e3f6c*>(GetManager());
    for (UnkActorNode_l7e3f6c* node = manager->actors; node; node = node->next) {
        UnkActor* actor = node->actor;
        if (!HasCollision(*actor))
            continue;
        UnkScenarioShape_l7e3db8* other = reinterpret_cast<UnkScenarioShape_l7e3db8*>(
            fn_7100864194(actor->field_0x2a0, &GameManagerIdTable().field_0xa88));
        if (!other)
            continue;
        UnkScenarioBox_l7e3db8 a = self->shape->Bounds();
        if (!Overlaps(a, other->Bounds()))
            continue;
        // The contact the shape test reports (vtable g_unk_7101a22c60).
        UnkScenarioContact_l7e3db8 contact;
        UnkShapeTester_A5_b68* tester = Tester();
        UnkColliderResult result =
            TestShapes(tester, self->shape->owner, Transform(self->shape), other->owner, Transform(other), &contact);
        if (result.bits & 1)
            return true;
    }
    return false;
}
