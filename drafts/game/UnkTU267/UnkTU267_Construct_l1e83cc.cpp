// Unit 267: constructor of a polymorphic render-state object (three arrays, then default state and
// sizes read from tunables). Names and layouts are placeholders.
#include <new>

#include "base/global/CRntVector.h"
#include "base/tunable/CTunable.h"
#include "types.h"

extern void* g_unk_7101a1eda0[];
f32 fn_7100133000();

struct UnkTU267State {
    void** vtable;
    base::global::CRntVector<void*> field_0x8;
    base::global::CRntVector<void*> field_0x30;
    base::global::CRntVector<void*> field_0x58;
    u64 field_0x80;
    u32 field_0x88;
    u8 pad_0x8c[4];
    u64 field_0x90;
    u32 field_0x98;
    u8 pad_0x9c[4];
    u64 field_0xa0;
    u64 field_0xa8;
    u64 field_0xb0;
    u64 field_0xb8;
    u64 field_0xc0;
    u64 field_0xc8;
    u64 field_0xd0;
    u64 field_0xd8;
    u64 field_0xe0;
    u32 field_0xe8;
    u32 field_0xec;
    u32 field_0xf0;
    f32 field_0xf4;
    u64 field_0xf8;
    u32 field_0x100;
    u32 field_0x104;
    u32 field_0x108;
    f32 field_0x10c;
    u64 field_0x110;
    u64 field_0x118;
    u64 field_0x120;
    u64 field_0x128;
    u64 field_0x130;
    f32 field_0x138;
    u32 field_0x13c;
    u64 field_0x140;
    u64 field_0x148;
    u64 field_0x150;
    u64 field_0x158;
    u64 field_0x160;
    u8 field_0x168;
    u8 field_0x169;
    u8 field_0x16a[3];
    u8 field_0x16d;
    u16 field_0x16e;
    u8 field_0x170;
};

void fn_71001e83cc(UnkTU267State* self, u32 size, bool flag) {
    self->vtable = &g_unk_7101a1eda0[2];
    new (&self->field_0x8) base::global::CRntVector<void*>(0xf);
    new (&self->field_0x30) base::global::CRntVector<void*>(0xf);
    new (&self->field_0x58) base::global::CRntVector<void*>(0xf);
    self->field_0xf8 = 0;
    self->field_0x140 = 0x3e4ccccd3e4ccccdULL;
    self->field_0x148 = 0x3f8000003e4ccccdULL;
    self->field_0x88 = 0;
    self->field_0x80 = 0;
    self->field_0x90 = 0;
    self->field_0x98 = 0;
    self->field_0xf0 = 0;
    self->field_0xf4 = 1.0f;
    self->field_0x100 = 0;
    self->field_0x104 = 0;
    self->field_0x108 = 0;
    self->field_0x10c = 1.0f;
    self->field_0x130 = 0;
    self->field_0x160 = 0;
    self->field_0x168 = 0;
    self->field_0x169 = 1;
    self->field_0x16a[0] = 0;
    self->field_0x16a[1] = 0;
    self->field_0x16a[2] = 0;
    self->field_0x16e = 1;
    self->field_0x170 = 0;
    self->field_0x138 = 1.0f;
    self->field_0x13c = size;
    self->field_0x16d = flag;
    self->field_0xa0 = 0;
    self->field_0xa8 = 0;
    self->field_0xb0 = 0;
    self->field_0xb8 = 0;
    self->field_0xc0 = 0x3f80000000000000ULL;
    self->field_0xc8 = 0;
    self->field_0xd0 = 0;
    self->field_0xd8 = 0x3f80000000000000ULL;
    self->field_0xe0 = 0;
    self->field_0xe8 = 0;
    self->field_0xec = 0;
    self->field_0x110 = 0;
    self->field_0x118 = 0;
    self->field_0x120 = 0;
    self->field_0x128 = 0;
    self->field_0x150 = 0x3f8000003f800000ULL;
    self->field_0x158 = 0;

    f32 width = (f32)fn_7100132f80();
    u32 w = (u32)(fn_7100133000() * width);
    f32 height = (f32)fn_7100132f90();
    u32 h = (u32)(fn_7100133000() * height);
    self->field_0xe0 = 0;
    self->field_0xe8 = w;
    self->field_0xec = h;
    self->field_0xf0 = 0;
    self->field_0xf4 = 1.0f;
    u32 a = fn_7100132fc0();
    u32 b = fn_7100132f90();
    self->field_0xf8 = 0;
    self->field_0x100 = a;
    self->field_0x104 = b;
    self->field_0x108 = 0;
    self->field_0x10c = 1.0f;
}
