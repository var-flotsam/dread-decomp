// UnkTU244: sets a view's projection (field of view, near/far) and places it at a position looking down -z.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"
#include "game/UnkTU244.h"
#include "game/UnkTU311.h"

struct UnkUnit282Element;
struct UnkLookAtView;

// The part of the view this function sets (the object fn_71001b7eb4 rebuilds).
struct UnkView_71001b7bb8 {
    u8 pad_0x0[0x74];
    f32 field_0x74;  // 0x74
    f32 field_0x78;  // 0x78
    f32 field_0x7c;  // 0x7c
    f32 field_0x80;  // 0x80
    f32 field_0x84;  // 0x84
    f32 field_0x88;  // 0x88
    f32 field_0x8c;  // 0x8c
    u8 pad_0x90[0x4];
    f32 field_0x94;  // 0x94
    f32 field_0x98;  // 0x98
    f32 field_0x9c;  // 0x9c
    u8 pad_0xa0[0x8];
    base::math::Vector3 field_0xa8;  // 0xa8
    base::math::Vector3 field_0xb4;  // 0xb4
    base::math::Vector3 field_0xc0;  // 0xc0
    base::math::Vector3 field_0xcc;  // 0xcc
    base::math::Vector3 field_0xd8;  // 0xd8
    u8 pad_0xe4[0x184];
    f32 field_0x268;  // 0x268
    f32 field_0x26c;  // 0x26c
    f32 field_0x270;  // 0x270
    f32 field_0x274;  // 0x274
    f32 field_0x278;  // 0x278
};

static inline f32 DegreesToRadians(f32 deg) {
    return (f32)(deg * 3.141592653589793 / 180.0);
}

static inline f32 SinOverCos(f32 a) {
    return __builtin_sinf(a) / __builtin_cosf(a);
}

// x is an angle in degrees, y and z two distances (z kept above y), key the position.
// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_71001b7bb8(UnkUnit282Element* element, void* key, f32 x, f32 y, f32 z) {
    auto* self = reinterpret_cast<UnkView_71001b7bb8*>(element);
    const base::math::Vector3* pos = static_cast<const base::math::Vector3*>(key);

    self->field_0x8c = __builtin_fmaxf(y, 0.01f);
    f32 hi = self->field_0x8c + 0.01f;
    self->field_0x88 = hi < z ? z : hi;

    f32 dist = __builtin_fmaxf(__builtin_fabsf(pos->z), 1.0f);
    self->field_0xcc.x = -1.0f;
    self->field_0xcc.y = 0.0f;
    self->field_0xcc.z = 0.0f;
    self->field_0xc0.x = 0.0f;
    self->field_0xc0.y = 1.0f;
    self->field_0xc0.z = 0.0f;
    self->field_0x9c = dist;
    self->field_0x74 = dist;

    self->field_0xa8.x = pos->x;
    self->field_0xa8.y = pos->y;
    self->field_0xa8.z = pos->z;
    self->field_0xb4.x = 0.0f;
    self->field_0xb4.y = 0.0f;
    self->field_0xb4.z = -1.0f;
    self->field_0x80 = x;
    f32 tx = dist * self->field_0xb4.x + self->field_0xa8.x;
    f32 ty = dist * self->field_0xb4.y + self->field_0xa8.y;
    f32 tz = dist * self->field_0xb4.z + self->field_0xa8.z;
    self->field_0xd8.x = tx;
    self->field_0xd8.y = ty;
    self->field_0xd8.z = tz;

    f32 half = DegreesToRadians(x) * 0.5f + DegreesToRadians(1.0f);
    self->field_0x268 = __builtin_sinf(half);
    f32 c = __builtin_cosf(half);
    self->field_0x26c = c;
    f32 inv = 1.0f / c;
    self->field_0x274 = c * c;
    self->field_0x278 = inv * self->field_0x268;
    self->field_0x270 = inv;

    self->field_0x7c = SinOverCos(DegreesToRadians(x * 0.5f));
    f32 rad = DegreesToRadians(fn_7100217ee0(self->field_0x80, self->field_0x94));
    self->field_0x84 = rad;
    self->field_0x78 = SinOverCos(self->field_0x98 * (rad * 0.5f));

    fn_71001b7eb4(reinterpret_cast<UnkLookAtView*>(self));
}
