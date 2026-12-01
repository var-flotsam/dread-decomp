#include "types.h"
#include "base/global/CRntVector.h"
#include "base/math/CVector4D.h"
#include "base/tunable/CTunable.h"
#include "game/UnkTU259.h"
#include "game/UnkRenderTargetA1.h"

struct UnkGfxA_b0154;

struct UnkRect_71001e8670 {
    u64 field_0x0;   // 0x0
    u64 field_0x8;   // 0x8
    u32 field_0x10;  // 0x10
    u32 field_0x14;  // 0x14
};

struct UnkOwner_71001e8670 {
    u8 pad_0x0[0xa0];
    UnkRenderTargetA1* field_0xa0;      // 0xa0
    u64 field_0xa8;                     // 0xa8
    UnkRect_71001e8670 field_0xb0;      // 0xb0
    UnkRect_71001e8670 field_0xc8;      // 0xc8
    u8 pad_0xe0[0x110 - 0xe0];
    base::math::CVector4D field_0x110;  // 0x110
    u8 pad_0x120[0x130 - 0x120];
    f32 field_0x130;                    // 0x130
    f32 field_0x134;                    // 0x134
    f32 field_0x138;                    // 0x138
    u8 pad_0x13c[0x16c - 0x13c];
    bool field_0x16c;                   // 0x16c
};

void fn_71001d2ea4(UnkRenderTargetA1* target, u32 a, u32* b, base::math::CVector4D* c);
void fn_71001d09a8(UnkRenderTargetA1* target, const base::math::CVector4D& v);
void fn_71001d09b8(UnkRenderTargetA1* target, f32 a, f32 b);
void fn_71001d09d0(UnkGfxA_b0154* self, f32 v);
void fn_71001d1ec8(UnkRenderTargetA1* target, f32 value);
void fn_71001e8a20(UnkOwner_71001e8670* self, UnkRect_71001e8670* rect);

void fn_71001e8670(UnkOwner_71001e8670* self, u32, f32 value, bool a, bool b, const base::math::CVector4D* color) {
    u32 out = 0;
    base::math::UnkVector4D v;
    fn_71001d2ea4(self->field_0xa0, 0, &out, &v);

    f32 x;
    f32 y;
    f32 z;
    if (self->field_0x16c) {
        x = self->field_0x110.x * v.w;
        y = self->field_0x110.y * v.w;
        z = self->field_0x110.z * v.w;
    } else {
        x = color->x;
        y = color->y;
        z = color->z;
    }

    fn_71001d09a8(self->field_0xa0, fn_710007b5c0(&self->field_0x110, v.w));
    fn_71001d09b8(self->field_0xa0, self->field_0x130, self->field_0x134);
    fn_71001ced08(self->field_0xa0, self->field_0x16c);
    fn_71001d09d0(reinterpret_cast<UnkGfxA_b0154*>(self->field_0xa0), self->field_0x138);
    fn_71001cc550(self->field_0xa0, a, b, 0);
    fn_71001d1ec8(self->field_0xa0, value);

    UnkRenderTargetA1* target = self->field_0xa0;
    // The byte at 0x3183666 of the render target, which the header still has as padding.
    bool flag = target->pad_0x317acc8[0x3183666 - 0x317acc8] != 0;
    if (self->field_0x16c) {
        fn_71001d1e78(target, 0.0f, 0.0f, flag ? 0.5f : 0.0f, 1.0f);
        fn_71001d1e78(self->field_0xa0, x, y, z, 1.0f);
    } else if (flag) {
        fn_71001d1e78(target, 0.0f, 0.0f, 0.5f, 1.0f);
    } else {
        fn_71001d1e78(target, color->x, color->y, color->z, 1.0f);
    }

    self->field_0xc8.field_0x0 = self->field_0xb0.field_0x0;
    self->field_0xc8.field_0x8 = self->field_0xb0.field_0x8;
    self->field_0xc8.field_0x10 = self->field_0xb0.field_0x10;
    self->field_0xc8.field_0x14 = self->field_0xb0.field_0x14;
    fn_71001e8a20(self, &self->field_0xc8);
    fn_71001ced08(self->field_0xa0, 0);
    self->field_0xa8 = 0;
}
