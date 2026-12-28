// Unit 1385 (a light component): clamps each component of the object's own colour to be non-negative and
// stores it in the light's data.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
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
    u8 pad_0x84[0x9c];
    UnkLightBase_l8e8d90* base;  // 0x120
};
static_assert(__builtin_offsetof(UnkColored_l8e8d90, base) == 0x120, "layout");

static inline f32 UnkClampPositive(f32 x) { return x <= 0.0f ? 0.0f : x; }

static inline CVector4D UnkClampColor(const CVector4D* v) {
    CVector4D c;
    c.x = UnkClampPositive(v->x);
    c.y = UnkClampPositive(v->y);
    c.z = UnkClampPositive(v->z);
    c.w = UnkClampPositive(v->w);
    return c;
}

void fn_71008e8d90(UnkColored_l8e8d90* self) {
    UnkLightOwner_l8e8d90* owner = self->base->owner;
    CVector4D value = self->color;
    CVector4D* color = &owner->data->color;
    CVector4D c = UnkClampColor(&value);
    Assign(*color, c);
}
