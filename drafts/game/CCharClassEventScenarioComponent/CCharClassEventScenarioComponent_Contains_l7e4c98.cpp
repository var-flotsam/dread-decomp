// CCharClassEventScenarioComponent's unit (tools/tu_map.py unit 1251): whether a point lies in the scenario's
// shape (+0xf8): its box is checked first, then a circle of size 10 at the point is tested against the shape.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "game/CAbilityGhostAura.h"
#include "game/UnkLavaDropsShape_A2_b71.h"
#include "game/UnkTU2509.h"
#include "game/UnkTU365.h"
#include "game/logic/collision/CCollider.h"
#include "game/logic/collision/UnkColliderResult.h"
#include "types.h"

// The contact a shape test reports (vtable g_unk_7101a22c60).
struct UnkPointContact_l7e4c98 {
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

    UnkPointContact_l7e4c98()
        : vtable(g_unk_7101a22c60 + 2), field_0x8(-1), point{}, field_0x18(0), field_0x1c(0), field_0x20(0),
          field_0x24(0), field_0x28(0), field_0x2c(0), field_0x30(0), field_0x34(0) {}
};

struct UnkPointBox_l7e4c98 {
    f32 min_x;
    f32 min_y;
    f32 max_x;
    f32 max_y;
};

// A shape with its bounding box, brought up to date (vf_0x98) when it is stale.
struct UnkPointShape_l7e4c98 {
    void** vtable;
    u8 pad_0x8[0x38];
    UnkPointBox_l7e4c98 box;  // 0x40
    u8 pad_0x50[0x10];
    bool stale;  // 0x60
    u8 pad_0x61[0xf7];
    void* owner;  // 0x158

    const UnkPointBox_l7e4c98& Bounds() {
        if (stale)
            reinterpret_cast<void (*)(UnkPointShape_l7e4c98*)>(vtable[0x98 / 8])(this);
        return box;
    }
};
static_assert(__builtin_offsetof(UnkPointShape_l7e4c98, owner) == 0x158, "layout");

struct UnkPointComponent_l7e4c98 {
    u8 pad_0x0[0xf8];
    UnkPointShape_l7e4c98* shape;  // 0xf8
};

static inline UnkShapeTester_A5_b68* Tester() {
    if (!g_unk_71726a47a0) {
        UnkShapeTester_A5_b68* t = static_cast<UnkShapeTester_A5_b68*>(AllocateObject(8, 0x3f));
        fn_7100d5134c(t);
        g_unk_71726a47a0 = t;
    }
    return g_unk_71726a47a0;
}

bool fn_71007e4c98(UnkPointComponent_l7e4c98* self, const base::math::CVector3D* point) {
    UnkPointShape_l7e4c98* shape = self->shape;
    if (!shape)
        return false;
    UnkPointBox_l7e4c98 box = shape->Bounds();
    {
        base::math::CVector2D p;
        fn_710007b430(&p, point);
        if (!(p.x >= box.min_x && p.x <= box.max_x))
            return false;
        if (!(p.y >= box.min_y))
            return false;
        if (!(p.y <= box.max_y))
            return false;
    }
    UnkLavaDropsShape_A2_b71 circle(point, 10.0f);
    UnkPointContact_l7e4c98 contact;
    UnkShapeTester_A5_b68* tester = Tester();
    void* owner = self->shape->owner;
    base::math::Matrix44 transform = fn_7100d36a2c(reinterpret_cast<UnkShape*>(self->shape));
    UnkColliderResult result =
        fn_7100d51368(tester, owner, &transform, &circle, reinterpret_cast<const base::math::Matrix44&>(circle.body),
                      reinterpret_cast<UnkShapeFilter_ovb0107*>(&contact), 0);
    if (result.bits & 1)
        return true;
    return false;
}
