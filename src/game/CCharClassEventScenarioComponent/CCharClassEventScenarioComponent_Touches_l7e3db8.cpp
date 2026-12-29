// CCharClassEventScenarioComponent's unit (tools/tu_map.py unit 1251): whether the scenario's shape (+0xf8)
// touches the player's shape, when the scenario is armed and not blocked. The boxes are compared first, then
// the shapes are tested with the shape tester (created on first use).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Matrix44.h"
#include "game/CAbilityGhostAura.h"
#include "game/CCharacterMovement.h"
#include "game/UnkGameManager.h"
#include "game/UnkScenarioBox_l7e3db8.h"
#include "game/UnkScenarioContact_l7e3db8.h"
#include "game/UnkScenarioShape_l7e3db8.h"
#include "game/UnkTU2509.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU365.h"
#include "game/logic/collision/CCollider.h"
#include "game/logic/collision/UnkColliderResult.h"
#include "types.h"

struct UnkScenarioPlayer_l7e3db8 {
    u8 pad_0x0[0x200];
    UnkFlagged* body;  // 0x200
};

struct UnkScenarioComponent_l7e3db8 {
    u8 pad_0x0[0xf8];
    UnkScenarioShape_l7e3db8* shape;  // 0xf8
    u8 pad_0x100[0xe7];
    bool armed;          // 0x1e7
    bool check_blocked;  // 0x1e8
    bool disabled;       // 0x1e9
};
static_assert(__builtin_offsetof(UnkScenarioComponent_l7e3db8, armed) == 0x1e7, "layout");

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

bool fn_71007e3db8(UnkScenarioComponent_l7e3db8* self) {
    if (self->disabled || !self->armed)
        return false;
    if (self->check_blocked && fn_7100df5740(g_unk_7101d47310))
        return false;
    UnkScenarioPlayer_l7e3db8* player =
        reinterpret_cast<UnkScenarioPlayer_l7e3db8*>(fn_7100dec788(g_unk_7101d47310));
    if (!player)
        return false;
    if (self->shape) {
        UnkScenarioShape_l7e3db8* other =
            reinterpret_cast<UnkScenarioShape_l7e3db8*>(fn_7100976588(player->body));
        if (other) {
            UnkScenarioBox_l7e3db8 a = self->shape->Bounds();
            const UnkScenarioBox_l7e3db8& b = other->Bounds();
            if (b.max_x >= a.min_x && b.min_y <= a.max_y && b.max_y >= a.min_y && b.min_x <= a.max_x) {
                UnkScenarioContact_l7e3db8 contact;
                UnkShapeTester_A5_b68* tester = Tester();
                UnkColliderResult result = TestShapes(tester, self->shape->owner, Transform(self->shape),
                                                      other->owner, Transform(other), &contact);
                if (result.bits & 1)
                    return true;
            }
        }
    }
    return false;
}
