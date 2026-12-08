// UnkTU958 unit: fn_710063afd4 tests the central unit's tracked shape at the player's position and at points
// 50 units to each side of the given position, and tells whether the shape edge lies between them.
// Names and layouts are placeholders.
#include "base/math/CVector.h"
#include "base/math/UnkZeroVector3.h"
#include "game/CAutsharpAIComponent.h"
#include "game/UnkGameManager.h"
#include "game/UnkShapeHit_A5_b68.h"
#include "game/UnkTU2509.h"
#include "game/UnkTU2547.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU365.h"
#include "base/global/CRntVector.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;

struct UnkPlayerView_l63afd4 {
    u8 pad_0x0[0x44];
    f32 x;
    u8 pad_0x48[0xc];
    f32 y;
    u8 pad_0x58[0xc];
    f32 z;
};
static_assert(__builtin_offsetof(UnkPlayerView_l63afd4, z) == 0x64, "layout");

struct UnkUnitView_l63afd4 {
    u8 pad_0x0[0x5a8];
    u8 part[8];
};

struct UnkLink_l63afd4 {
    u8 pad_0x0[0x10];
    void* field_0x10;
};

struct UnkTrackerView_l63afd4 {
    u8 pad_0x0[0x30];
    void* shape;
};

static inline UnkDoorRegistry_b61* GetRegistry_l63afd4() {
    if (!g_unk_71726bee10) {
        UnkDoorRegistry_b61* r = static_cast<UnkDoorRegistry_b61*>(AllocateObject(4, 0x3f));
        fn_7100ddb6dc(r);
        g_unk_71726bee10 = r;
    }
    return g_unk_71726bee10;
}

static inline UnkShapeTester_A5_b68* GetTester_l63afd4() {
    if (!g_unk_71726a47a0) {
        UnkShapeTester_A5_b68* t = static_cast<UnkShapeTester_A5_b68*>(AllocateObject(8, 0x3f));
        fn_7100d5134c(t);
        g_unk_71726a47a0 = t;
    }
    return g_unk_71726a47a0;
}

bool fn_710063afd4(void* self, const CVector3D* pos) {
    UnkPlayerView_l63afd4* player =
        reinterpret_cast<UnkPlayerView_l63afd4*>(fn_7100dec788(g_unk_7101d47310));
    UnkUnitView_l63afd4* unit = reinterpret_cast<UnkUnitView_l63afd4*>(
        fn_7100ddb768(reinterpret_cast<UnkUnit2547*>(GetRegistry_l63afd4())));
    if (!unit)
        return false;
    UnkLink_l63afd4* link = reinterpret_cast<UnkLink_l63afd4*>(
        *fn_71002a76a4(reinterpret_cast<UnkBreakablePart*>(unit->part)));
    if (!link || !link->field_0x10)
        return false;
    UnkTrackerView_l63afd4* tracker = reinterpret_cast<UnkTrackerView_l63afd4*>(fn_710028aca8(link->field_0x10));
    if (!tracker || !tracker->shape)
        return false;
    UnkShapeTester_A5_b68* tester = GetTester_l63afd4();

    // Points 50 units to each side of pos, and the player's position, all projected to 2D.
    CVector2D left;
    CVector3D point = {pos->x - 50.0f, pos->y - 0.0f, pos->z - 0.0f};
    fn_710007b430(&left, &point);
    CVector2D right;
    point = {pos->x + 50.0f, pos->y + 0.0f, pos->z + 0.0f};
    fn_710007b430(&right, &point);
    CVector2D at;
    point = {player->x, player->y, player->z};
    fn_710007b430(&at, &point);

    u32 inside = fn_7100d572f8(tester, tracker->shape, &at, &g_unk_710164779c, 0).flags;
    u32 hitLeft = fn_7100d572f8(tester, tracker->shape, &left, &g_unk_710164779c, 0).flags;
    u32 hitRight = fn_7100d572f8(tester, tracker->shape, &right, &g_unk_710164779c, 0).flags;
    if (inside & 1)
        return (hitLeft & hitRight & 1) == 0;
    return (hitLeft | hitRight) & 1;
}
