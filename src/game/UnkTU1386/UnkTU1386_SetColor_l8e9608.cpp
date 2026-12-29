// UnkTU1386: clamps the colour stored in an object to be non-negative and stores it in the
// data of its owner.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector4D.h"
#include "base/math/CVectorOps.h"
#include "game/UnkSceneLight_0x140.h"
#include "types.h"

using base::math::CVector4D;

struct UnkColorHolder_l8e9608 {
    u8 pad_0x0[0x74];
    CVector4D value;
    u8 pad_0x84[0x120 - 0x84];
    UnkSceneLight_0x140* base;
};

static inline f32 UnkClampPositive(f32 x) { return x <= 0.0f ? 0.0f : x; }

static inline CVector4D UnkClampColor(const CVector4D* v) {
    CVector4D c;
    c.x = UnkClampPositive(v->x);
    c.y = UnkClampPositive(v->y);
    c.z = UnkClampPositive(v->z);
    c.w = UnkClampPositive(v->w);
    return c;
}

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_71008e9608(UnkColorHolder_l8e9608* self) {
    CVector4D v = self->value;
    CVector4D* color = &self->base->field_0x138->field_0x78->field_0x3c;
    CVector4D c = UnkClampColor(&v);
    Assign(*color, c);
}
