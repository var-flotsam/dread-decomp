// Unit 1159: constructor of a polymorphic object, setting every field to its default.
// Names and layouts are placeholders.
#include "base/color/CColor4F.h"
#include "types.h"

extern char g_unk_7101a6d9f0[];
void fn_71007457cc(void* sub);
void fn_7100745714();

struct UnkObj1159 {
    const void* vtable;
    u64 field_0x08;
    u64 field_0x10;
    u64 field_0x18;
    s32 field_0x20;
    u16 field_0x24;
    u8 pad_0x26[6];
    u32 field_0x2c[6];
    u8 pad_0x44[8];
    u8 field_0x4c;
    u8 pad_0x4d[3];
    u64 field_0x50;
    u64 field_0x58;
    u32 field_0x60;
    f32 field_0x64[4];
    u8 pad_0x74[4];
    u8 sub_0x78[0x50];
    UnkObj1159* field_0xc8;
    void (*field_0xd0)();
    u64 field_0xd8;
    u32 field_0xe0;
    u8 pad_0xe4[4];
    u64 field_0xe8;
    u64 field_0xf0;
    u64 field_0xf8;
    u64 field_0x100;
    base::color::CColor4F color_0x108;
    base::color::CColor4F color_0x118;
    u64 field_0x128;
    u64 field_0x130;
    u64 field_0x138;
    u64 field_0x140;
    u64 field_0x148;
    u8 field_0x150;
    u8 pad_0x151[7];
    u64 field_0x158;
    u64 field_0x160;
    u64 field_0x168;
    u16 field_0x170;
    u8 pad_0x172[2];
    u8 field_0x174[14];
    f32 field_0x184;
    u8 field_0x188;
};
static_assert(__builtin_offsetof(UnkObj1159, field_0x188) == 0x188);
static_assert(__builtin_offsetof(UnkObj1159, field_0xd0) == 0xd0);
static_assert(__builtin_offsetof(UnkObj1159, color_0x118) == 0x118);

void fn_7100744c80(UnkObj1159* self) {
    self->field_0x20 = -1;
    const void* vtable = g_unk_7101a6d9f0 + 0x10;
    self->field_0x4c = 0;
    self->field_0x10 = 0;
    self->field_0x18 = 0;
    self->field_0x24 = 0x100;
    self->vtable = vtable;
    self->field_0x08 = 0;
    for (u32& v : self->field_0x2c)
        v = 0;
    self->field_0x60 = 0;
    self->field_0x64[0] = 1.0f;
    self->field_0x64[1] = 1.0f;
    self->field_0x50 = 0;
    self->field_0x58 = 0;
    self->field_0x64[2] = 1.0f;
    self->field_0x64[3] = 1.0f;
    fn_71007457cc(self->sub_0x78);
    self->field_0xd8 = 0;
    self->field_0xe0 = 0;
    self->field_0x148 = 0;
    self->field_0x150 = 0;
    self->field_0x168 = 0;
    self->field_0x170 = 0;
    self->field_0xe8 = 0;
    self->field_0xf0 = 0;
    self->field_0xf8 = 0;
    self->field_0x100 = 0;
    self->color_0x108.Set(1.0f, 1.0f, 1.0f, 1.0f);
    self->color_0x118.Set(1.0f, 1.0f, 1.0f, 1.0f);
    self->field_0x128 = 0;
    self->field_0x130 = 0;
    self->field_0x138 = 0;
    self->field_0x140 = 0;
    self->field_0x158 = 0;
    self->field_0x160 = 0;
    for (u8& v : self->field_0x174)
        v = 0;
    self->field_0x184 = 1.0f;
    self->field_0x188 = 1;
    self->field_0xc8 = self;
    self->field_0xd0 = fn_7100745714;
}
