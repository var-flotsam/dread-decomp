// Unit 264: constructor of an object with a vtable, a few float/flag fields and two growing arrays.
// Names and layouts are placeholders.
#include "base/global/CRntVector.h"
#include "types.h"

extern void* g_unk_7101a1eae8[];

struct UnkTU264Object {
    void** vtable;  // 0x0
    bool field_0x8;
    bool field_0x9;
    u8 pad_0xa[6];
    u64 field_0x10;
    u64 field_0x18;
    u32 field_0x20;
    u8 pad_0x24[4];
    u64 field_0x28;
    u32 field_0x30;
    u8 pad_0x34[4];
    u64 field_0x38;
    u32 field_0x40;
    u8 pad_0x44[4];
    u64 field_0x48;
    u64 field_0x50;
    u64 field_0x58;
    u64 field_0x60;
    f32 field_0x68;
    f32 field_0x6c;
    u64 field_0x70;
    u64 field_0x78;
    f32 field_0x80;
    u32 field_0x84;
    u64 field_0x88;
    u32 field_0x90;
    f32 field_0x94;
    u64 field_0x98;
    u64 field_0xa0;
    f32 field_0xa8;
    u8 pad_0xac[4];
    u64 field_0xb0;
    u8 pad_0xb8[8];
    u64 field_0xc0;
    bool field_0xc8;
    u8 pad_0xc9[7];
    u64 field_0xd0;
    base::global::CRntVector<void*> items0;  // 0xd8
    base::global::CRntVector<void*> items1;  // 0x100
};

void fn_71001e5284(UnkTU264Object* self) {
    self->field_0x8 = true;
    self->field_0x9 = true;
    self->field_0x28 = 0;
    self->field_0x30 = 0;
    self->field_0x38 = 0;
    self->field_0x40 = 0;
    self->field_0x20 = 0;
    self->field_0xa0 = 0;
    self->field_0xa8 = 1.0f;
    self->field_0x68 = 1.0f;
    self->field_0x6c = 1.0f;
    self->field_0xb0 = 0;
    self->field_0xc0 = 0;
    self->field_0x10 = 0;
    self->field_0x18 = 0;
    self->field_0x48 = 0;
    self->field_0x50 = 0;
    self->field_0x58 = 0;
    self->field_0x60 = 0;
    self->field_0x70 = 0;
    self->field_0x78 = 0;
    self->field_0x80 = 0;
    self->field_0x84 = 0;
    self->field_0x88 = 0;
    self->field_0x90 = 0;
    self->field_0x94 = 0;
    self->field_0x98 = 0;
    self->field_0x80 = 1.0f;
    self->field_0x94 = 1.0f;
    self->vtable = g_unk_7101a1eae8 + 2;
    self->field_0xc8 = false;
    self->field_0xd0 = 0;
    new (&self->items0) base::global::CRntVector<void*>(8);
    new (&self->items1) base::global::CRntVector<void*>(8);
}
