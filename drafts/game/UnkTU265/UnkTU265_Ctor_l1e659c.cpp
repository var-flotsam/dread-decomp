// Unit 265: constructor of an object with a vtable, scalar state defaulting to 1.0f and four empty arrays.
// Names and layouts are placeholders.
#include <new>

#include "base/global/CRntVector.h"
#include "types.h"

extern void* g_unk_7101a1ec38[];

struct UnkTU265Quad {
    f32 x, y, z, w;
};

struct UnkTU265Object {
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
    UnkTU265Quad quad0;  // 0x80
    UnkTU265Quad quad1;  // 0x90
    u64 field_0xa0;
    f32 field_0xa8;
    u8 pad_0xac[4];
    u64 field_0xb0;
    u8 pad_0xb8[8];
    u64 field_0xc0;
    bool field_0xc8;
    u8 pad_0xc9[7];
    u64 field_0xd0;
    u64 field_0xd8;
    base::global::CRntVector<void*> items0;  // 0xe0
    base::global::CRntVector<void*> items1;  // 0x108
    base::global::CRntVector<void*> items2;  // 0x130
    base::global::CRntVector<void*> items3;  // 0x158
};
static_assert(__builtin_offsetof(UnkTU265Object, items0) == 0xe0, "UnkTU265Object layout");
static_assert(__builtin_offsetof(UnkTU265Object, items3) == 0x158, "UnkTU265Object layout");

void fn_71001e659c(UnkTU265Object* self) {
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
    self->field_0xc8 = false;
    self->field_0x10 = 0;
    self->field_0x18 = 0;
    self->field_0x48 = 0;
    self->field_0x50 = 0;
    self->field_0x58 = 0;
    self->field_0x60 = 0;
    self->field_0x70 = 0;
    self->field_0x78 = 0;
    self->quad0 = UnkTU265Quad{};
    self->quad1 = UnkTU265Quad{};
    self->quad0.x = 1.0f;
    self->quad1.y = 1.0f;
    self->vtable = &g_unk_7101a1ec38[2];
    new (&self->items0) base::global::CRntVector<void*>(8);
    new (&self->items1) base::global::CRntVector<void*>(8);
    new (&self->items2) base::global::CRntVector<void*>(8);
    new (&self->items3) base::global::CRntVector<void*>(8);
    self->field_0xd0 = 0;
    self->field_0xd8 = 0;
}
