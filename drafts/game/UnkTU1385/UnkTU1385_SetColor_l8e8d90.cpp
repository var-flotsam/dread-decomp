// UnkTU1385: clamps the colour stored in the object to be non-negative and stores it in the
// light's data. Names and layouts are placeholders.
#include "base/math/CVector4D.h"
#include "base/math/CVectorOps.h"
#include "types.h"

using base::math::CVector4D;

struct UnkLightData_l8e8d90 {
    u8 pad_0x0[0x3c];
    CVector4D color;
};

struct UnkLightOwner_l8e8d90 {
    u8 pad_0x0[0x78];
    UnkLightData_l8e8d90* data;
};

struct UnkLightBase_l8e8d90 {
    u8 pad_0x0[0x140];
    UnkLightOwner_l8e8d90* owner;
};

struct UnkColored_l8e8d90 {
    u8 pad_0x0[0x74];
    CVector4D color;
    u8 pad_0x84[0x120 - 0x84];
    UnkLightBase_l8e8d90* base;
};

static inline f32 UnkClampPositive(f32 x) { return x <= 0.0f ? 0.0f : x; }

static inline CVector4D UnkClampColor(const CVector4D* v) {
    f32 x = v->x, y = v->y, z = v->z, w = v->w;
    CVector4D c;
    c.x = UnkClampPositive(x);
    c.y = UnkClampPositive(y);
    c.z = UnkClampPositive(z);
    c.w = UnkClampPositive(w);
    return c;
}

void fn_71008e8d90(UnkColored_l8e8d90* self) {
    CVector4D* color = &self->base->owner->data->color;
    CVector4D c = UnkClampColor(&self->color);
    Assign(*color, c);
}
