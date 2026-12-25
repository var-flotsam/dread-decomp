// UnkTU1387: clamps the object's colour components to be non-negative and stores them in the
// light data it points to.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector4D.h"
#include "base/math/CVectorOps.h"
#include "types.h"

using base::math::CVector4D;

struct UnkLightData_l8e9f0c {
    u8 pad_0x0[0x3c];
    CVector4D color;
};

struct UnkLightOwner_l8e9f0c {
    u8 pad_0x0[0x78];
    UnkLightData_l8e9f0c* data;
};

struct UnkLightBase_l8e9f0c {
    u8 pad_0x0[0x138];
    UnkLightOwner_l8e9f0c* owner;
};

struct UnkColored_l8e9f0c {
    u8 pad_0x0[0x74];
    CVector4D color;
    u8 pad_0x84[0x120 - 0x84];
    UnkLightBase_l8e9f0c* base;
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
void fn_71008e9f0c(UnkColored_l8e9f0c* self) {
    f32 x = self->color.x;
    f32 y = self->color.y;
    f32 z = self->color.z;
    f32 w = self->color.w;
    CVector4D* color = &self->base->owner->data->color;
    CVector4D c;
    c.x = UnkClampPositive(x);
    c.y = UnkClampPositive(y);
    c.z = UnkClampPositive(z);
    c.w = UnkClampPositive(w);
    Assign(*color, c);
}
