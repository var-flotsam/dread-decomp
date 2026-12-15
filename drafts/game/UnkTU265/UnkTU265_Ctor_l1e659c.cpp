// Unit 265: constructor of an object with a vtable, scalar state defaulting to 1.0f and four empty arrays.
// Names and layouts are placeholders.
#include <new>

#include "base/global/CRntVector.h"
#include "types.h"

extern void* g_unk_7101a1ec38[];

struct UnkTU265Quad {
    f32 x = 0.0f, y = 0.0f, z = 0.0f, w = 0.0f;
};

struct UnkTU265Object {
    void** vtable = nullptr;  // 0x0
    bool field_0x8 = true;
    bool field_0x9 = true;
    u8 pad_0xa[6];
    u64 field_0x10 = 0;
    u64 field_0x18 = 0;
    u32 field_0x20 = 0;
    u8 pad_0x24[4];
    u64 field_0x28 = 0;
    u32 field_0x30 = 0;
    u8 pad_0x34[4];
    u64 field_0x38 = 0;
    u32 field_0x40 = 0;
    u8 pad_0x44[4];
    u64 field_0x48 = 0;
    u64 field_0x50 = 0;
    u64 field_0x58 = 0;
    u64 field_0x60 = 0;
    f32 field_0x68 = 1.0f;
    f32 field_0x6c = 1.0f;
    u64 field_0x70 = 0;
    u64 field_0x78 = 0;
    UnkTU265Quad quad0;  // 0x80
    UnkTU265Quad quad1;  // 0x90
    u64 field_0xa0 = 0;
    f32 field_0xa8 = 1.0f;
    u8 pad_0xac[4];
    u64 field_0xb0 = 0;
    u8 pad_0xb8[8];
    u64 field_0xc0 = 0;
    bool field_0xc8 = false;
    u8 pad_0xc9[7];
    u64 field_0xd0 = 0;
    u64 field_0xd8 = 0;
    base::global::CRntVector<void*> items0{8};  // 0xe0
    base::global::CRntVector<void*> items1{8};  // 0x108
    base::global::CRntVector<void*> items2{8};  // 0x130
    base::global::CRntVector<void*> items3{8};  // 0x158

    UnkTU265Object() : field_0x68(1.0f), field_0x6c(1.0f), field_0xa8(1.0f) {
        field_0x8 = true;
        quad0.x = 1.0f;
        quad1.y = 1.0f;
        vtable = &g_unk_7101a1ec38[2];
        field_0xd0 = 0;
        field_0xd8 = 0;
    }
};
static_assert(__builtin_offsetof(UnkTU265Object, items0) == 0xe0, "UnkTU265Object layout");
static_assert(__builtin_offsetof(UnkTU265Object, items3) == 0x158, "UnkTU265Object layout");

void fn_71001e659c(UnkTU265Object* self) {
    new (self) UnkTU265Object();
}
