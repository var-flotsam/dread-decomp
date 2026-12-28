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

struct UnkScenarioComponent_l7e4c98 {
    u8 pad_0x0[0xf8];
    UnkScenarioShape_l7e3db8* shape;  // 0xf8
};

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

static inline bool InBox(const UnkScenarioBox_l7e3db8& box, const base::math::CVector3D* point) {
    base::math::CVector2D p;
    fn_710007b430(&p, point);
    if (!(p.x >= box.min_x && p.x <= box.max_x))
        return false;
    if (!(p.y >= box.min_y))
        return false;
    return p.y <= box.max_y;
}

bool fn_71007e4c98(UnkScenarioComponent_l7e4c98* self, const base::math::CVector3D* point) {
    if (self->shape) {
        UnkScenarioBox_l7e3db8 box = self->shape->Bounds();
        if (InBox(box, point)) {
            UnkLavaDropsShape_A2_b71 circle(point, 10.0f);
            UnkScenarioContact_l7e3db8 contact;
            UnkShapeTester_A5_b68* tester = Tester();
            UnkColliderResult result =
                TestShapes(tester, self->shape->owner, Transform(self->shape), &circle,
                           reinterpret_cast<const base::math::Matrix44&>(circle.body), &contact);
            if (result.bits & 1)
                return true;
        }
    }
    return false;
}
