// CAutsharpAIComponent's unit (tools/tu_map.py unit 572): whether the point ahead of the owner (its position
// plus the component's direction times twice the owner's reach) lies on the shape the central unit's tracker
// holds, tested with the shared shape tester.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/math/CVector.h"
#include "base/math/CVectorOps.h"
#include "base/math/UnkZeroVector3.h"
#include "game/CAutsharpAIComponent.h"
#include "game/UnkBreakableTarget.h"
#include "game/UnkShapeHit_A5_b68.h"
#include "game/UnkTU2509.h"
#include "game/UnkTU2547.h"
#include "game/UnkTU365.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;

// The central unit: its breakable part is at +0x5a8.
struct UnkCentralUnitLayout_l3cb720 {
    u8 pad_0x0[0x5a8];
    u8 part[1];  // 0x5a8
};

// The tracker found for the target: its shape is at +0x30.
struct UnkTrackerLayout_l3cb720 {
    u8 pad_0x0[0x30];
    void* shape;  // 0x30
};

// The owning actor: its translation is at +0x44, +0x54 and +0x64, its reach at +0x37c.
struct UnkAutsharpOwner_l3cb720 {
    u8 pad_0x0[0x44];
    f32 x;  // 0x44
    u8 pad_0x48[0xc];
    f32 y;  // 0x54
    u8 pad_0x58[0xc];
    f32 z;  // 0x64
    u8 pad_0x68[0x314];
    f32 reach;  // 0x37c
};

struct UnkAutsharpAI_l3cb720 {
    u8 pad_0x0[0x30];
    UnkAutsharpOwner_l3cb720* owner;  // 0x30
    u8 pad_0x38[0x14728];
    CVector3D dir;  // 0x14760
};
static_assert(__builtin_offsetof(UnkAutsharpAI_l3cb720, dir) == 0x14760, "dir");
static_assert(__builtin_offsetof(UnkAutsharpOwner_l3cb720, reach) == 0x37c, "reach");

static inline UnkShapeTester_A5_b68* GetTester_l3cb720() {
    if (!g_unk_71726a47a0) {
        UnkShapeTester_A5_b68* t = static_cast<UnkShapeTester_A5_b68*>(AllocateObject(8, 0x3f));
        fn_7100d5134c(t);
        g_unk_71726a47a0 = t;
    }
    return g_unk_71726a47a0;
}

static inline CVector3D Pos_l3cb720(const UnkAutsharpOwner_l3cb720* a) {
    return {a->x, a->y, a->z};
}

bool fn_71003cb720(UnkAutsharpAI_l3cb720* self) {
    UnkDoorRegistry_b61* reg = g_unk_71726bee10;
    if (!reg) {
        reg = static_cast<UnkDoorRegistry_b61*>(AllocateObject(4, 0x3f));
        fn_7100ddb6dc(reg);
        g_unk_71726bee10 = reg;
    }
    UnkCentralUnit* unit = fn_7100ddb768(reinterpret_cast<UnkUnit2547*>(reg));
    if (!unit)
        return false;
    auto* layout = reinterpret_cast<UnkCentralUnitLayout_l3cb720*>(unit);
    UnkBreakableTarget* target = *fn_71002a76a4(reinterpret_cast<UnkBreakablePart*>(layout->part));
    if (!target)
        return false;
    if (!target->field_0x10)
        return false;
    auto* tracker = reinterpret_cast<UnkTrackerLayout_l3cb720*>(fn_710028aca8(target->field_0x10));
    if (!tracker)
        return false;
    if (!tracker->shape)
        return false;

    const CVector3D& dir = self->dir;
    UnkShapeTester_A5_b68* tester = GetTester_l3cb720();
    CVector2D pos;
    {
        const UnkAutsharpOwner_l3cb720* owner = self->owner;
        CVector3D ahead = Pos_l3cb720(owner) + dir * (owner->reach + owner->reach);
        fn_710007b430(&pos, &ahead);
    }
    return fn_7100d572f8(tester, tracker->shape, &pos, &g_unk_710164779c, 0).flags & 1;
}
