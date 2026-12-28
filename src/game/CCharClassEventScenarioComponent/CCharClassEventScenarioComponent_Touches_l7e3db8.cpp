// CCharClassEventScenarioComponent's unit (tools/tu_map.py unit 1251): whether the scenario's shape (+0xf8)
// touches the player's shape, when the scenario is armed and not blocked. The boxes are compared first, then
// the shapes are tested with the shape tester (created on first use).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Matrix44.h"
#include "game/CAbilityGhostAura.h"
#include "game/CCharacterMovement.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU2509.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU365.h"
#include "game/logic/collision/CCollider.h"
#include "game/logic/collision/UnkColliderResult.h"
#include "types.h"

// The contact a shape test reports (vtable g_unk_7101a22c60).
struct UnkScenarioContact_l7e3db8 {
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

    UnkScenarioContact_l7e3db8()
        : vtable(g_unk_7101a22c60 + 2), field_0x8(-1), point{}, field_0x18(0), field_0x1c(0), field_0x20(0),
          field_0x24(0), field_0x28(0), field_0x2c(0), field_0x30(0), field_0x34(0) {}
};

struct UnkScenarioBox_l7e3db8 {
    f32 min_x;
    f32 min_y;
    f32 max_x;
    f32 max_y;
};

// A shape with its bounding box, brought up to date (vf_0x98) when it is stale.
struct UnkScenarioShape_l7e3db8 {
    void** vtable;
    u8 pad_0x8[0x38];
    UnkScenarioBox_l7e3db8 box;  // 0x40
    u8 pad_0x50[0x10];
    bool stale;  // 0x60
    u8 pad_0x61[0xf7];
    void* owner;  // 0x158

    const UnkScenarioBox_l7e3db8& Bounds() {
        if (stale)
            reinterpret_cast<void (*)(UnkScenarioShape_l7e3db8*)>(vtable[0x98 / 8])(this);
        return box;
    }
};
static_assert(__builtin_offsetof(UnkScenarioShape_l7e3db8, owner) == 0x158, "layout");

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
