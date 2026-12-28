// tools/tu_map.py unit 958: whether the edge of the central unit's tracked shape runs between the player and a
// position, taken 50 units to each side of it (the player inside and a side outside, or the reverse).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkNoArg.h"
#include "base/global/CRntVector.h"
#include "base/math/CVector.h"
#include "base/math/CVectorOps.h"
#include "base/math/UnkZeroVector3.h"
#include "base/math/Vector3.h"
#include "game/CAutsharpAIComponent.h"
#include "game/UnkBreakableTarget.h"
#include "game/UnkGameManager.h"
#include "game/UnkShapeHit_A5_b68.h"
#include "game/UnkTU2509.h"
#include "game/UnkTU2547.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU365.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;

// The player: its translation is at +0x44, +0x54 and +0x64.
struct UnkPlayerLayout_l63afd4 {
    u8 pad_0x0[0x44];
    f32 x;  // 0x44
    u8 pad_0x48[0xc];
    f32 y;  // 0x54
    u8 pad_0x58[0xc];
    f32 z;  // 0x64
};
static_assert(__builtin_offsetof(UnkPlayerLayout_l63afd4, z) == 0x64, "layout");

// The central unit: its breakable part is at +0x5a8.
struct UnkCentralUnitLayout_l63afd4 {
    u8 pad_0x0[0x5a8];
    u8 part[1];  // 0x5a8
};

// The tracker found for the target: its shape is at +0x30.
struct UnkTrackerLayout_l63afd4 {
    u8 pad_0x0[0x30];
    void* shape;  // 0x30
};

// A 3D point projected to 2D.
struct UnkPlanePoint_l63afd4 : CVector2D {
    explicit UnkPlanePoint_l63afd4(const CVector3D& v) { fn_710007b430(this, &v); }
};

static inline UnkShapeTester_A5_b68* GetTester_l63afd4() {
    if (!g_unk_71726a47a0) {
        UnkShapeTester_A5_b68* t = static_cast<UnkShapeTester_A5_b68*>(AllocateObject(8, 0x3f));
        fn_7100d5134c(t);
        g_unk_71726a47a0 = t;
    }
    return g_unk_71726a47a0;
}

static inline CVector3D Pos_l63afd4(const UnkPlayerLayout_l63afd4* a) {
    return {a->x, a->y, a->z};
}

static inline UnkShapeHit_A5_b68 HitTest_l63afd4(UnkShapeTester_A5_b68* tester, void* shape, const CVector2D& at) {
    return fn_7100d572f8(tester, shape, &at, &g_unk_710164779c, 0);
}

bool fn_710063afd4(UnkNoArg, base::math::Vector3 position) {
    const CVector3D& pos = reinterpret_cast<const CVector3D&>(position);
    auto* player = reinterpret_cast<UnkPlayerLayout_l63afd4*>(fn_7100dec788(g_unk_7101d47310));
    UnkDoorRegistry_b61* reg = g_unk_71726bee10;
    if (!reg) {
        reg = static_cast<UnkDoorRegistry_b61*>(AllocateObject(4, 0x3f));
        fn_7100ddb6dc(reg);
        g_unk_71726bee10 = reg;
    }
    UnkCentralUnit* unit = fn_7100ddb768(reinterpret_cast<UnkUnit2547*>(reg));
    if (!unit)
        return false;
    auto* layout = reinterpret_cast<UnkCentralUnitLayout_l63afd4*>(unit);
    UnkBreakableTarget* target = *fn_71002a76a4(reinterpret_cast<UnkBreakablePart*>(layout->part));
    if (!target)
        return false;
    if (!target->field_0x10)
        return false;
    auto* tracker = reinterpret_cast<UnkTrackerLayout_l63afd4*>(fn_710028aca8(target->field_0x10));
    if (!tracker)
        return false;
    if (!tracker->shape)
        return false;

    UnkShapeTester_A5_b68* tester = GetTester_l63afd4();
    UnkPlanePoint_l63afd4 left(pos - CVector3D{50.0f, 0.0f, 0.0f});
    UnkPlanePoint_l63afd4 right(pos + CVector3D{50.0f, 0.0f, 0.0f});
    bool player_in = HitTest_l63afd4(tester, tracker->shape, UnkPlanePoint_l63afd4(Pos_l63afd4(player))).flags & 1;
    bool left_in = HitTest_l63afd4(tester, tracker->shape, left).flags & 1;
    bool right_in = HitTest_l63afd4(tester, tracker->shape, right).flags & 1;
    if (player_in)
        return !left_in || !right_in;
    return left_in || right_in;
}
