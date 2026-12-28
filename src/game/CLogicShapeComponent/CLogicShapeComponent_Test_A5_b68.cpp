// CLogicShapeComponent's unit: tests whether an object's position (its matrix's translation, +0x44/+0x54/+0x64,
// projected to 2D by fn_710007b430) hits the shape at +0x30, through the lazily created shape tester
// (g_unk_71726a47a0, 8 bytes, built by fn_7100d5134c; fn_7100d572f8 with the zero vector).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/math/CVector.h"
#include "base/math/UnkZeroVector3.h"
#include "game/UnkTU2509.h"
#include "game/UnkTU365.h"
#include "game/UnkShapeHit_A5_b68.h"
#include "types.h"

struct UnkShapeTester_A5_b68;

struct UnkShapeObject_A5_b68 {
    u8 pad_0x0[0x44];
    f32 x;
    u8 pad_0x48[0xc];
    f32 y;
    u8 pad_0x58[0xc];
    f32 z;
};

static inline base::math::CVector3D Position_A5_b68(const UnkShapeObject_A5_b68* obj) {
    base::math::CVector3D r;
    r.x = obj->x;
    r.y = obj->y;
    r.z = obj->z;
    return r;
}

struct UnkLogicShape_A5_b68 {
    u8 pad_0x0[0x30];
    void* shape;
};

static inline UnkShapeTester_A5_b68* GetTester_A5_b68() {
    if (!g_unk_71726a47a0) {
        UnkShapeTester_A5_b68* t = static_cast<UnkShapeTester_A5_b68*>(AllocateObject(8, 0x3f));
        fn_7100d5134c(t);
        g_unk_71726a47a0 = t;
    }
    return g_unk_71726a47a0;
}

bool CLogicShapeComponent_TestObjectPositionAgainstShape(UnkLogicShape_A5_b68* self, const UnkShapeObject_A5_b68* obj) {
    if (!obj || !self->shape)
        return false;
    UnkShapeTester_A5_b68* tester = GetTester_A5_b68();
    base::math::CVector2D pos;
    {
        base::math::CVector3D v = Position_A5_b68(obj);
        fn_710007b430(&pos, &v);
    }
    return fn_7100d572f8(tester, self->shape, &pos, &g_unk_710164779c, 0).flags & 1;
}
