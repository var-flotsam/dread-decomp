// Unit 243: activates one slot of an object, allocating its zeroed per-slot buffers and its two pooled
// objects, and counts the active slots. Names and layouts are placeholders.
#include "base/global/CRntVector.h"
#include "game/UnkTU174.h"
#include "game/UnkTU182.h"
#include "types.h"

extern u32 g_unk_716e5546f4;
extern void* g_unk_716e554700;
extern s32 g_unk_716e5546f0;

struct UnkElem12_l1b7158 {
    f32 x, y, z;
};
struct UnkElem8_l1b7158 {
    f32 x, y;
};
struct UnkElem16_l1b7158 {
    f32 x, y, z, w;
};

struct UnkSlot_l1b7158 {
    UnkObj_7100161b90* field_0x0;    // 0x1e0
    UnkObj_71001541a0* field_0x8;    // 0x1e8
    UnkElem12_l1b7158* field_0x10;   // 0x1f0
    UnkElem12_l1b7158* field_0x18;   // 0x1f8
    UnkElem12_l1b7158* field_0x20;   // 0x200
    UnkElem12_l1b7158* field_0x28;   // 0x208
    UnkElem8_l1b7158* field_0x30;    // 0x210
    UnkElem16_l1b7158* field_0x38;   // 0x218
    UnkElem16_l1b7158* field_0x40;   // 0x220
    u8 pad_0x48[4];
    u8 active;                       // 0x4c
    u8 pad_0x4d[3];
};
static_assert(sizeof(UnkSlot_l1b7158) == 0x50, "slot");

struct UnkSlotOwner_l1b7158 {
    u8 pad_0x0[0x1dc];
    u32 count;                       // 0x1dc
    UnkSlot_l1b7158 slots[2];        // 0x1e0
    u8 pad_0x280[0x74];
    u32 mode;                        // 0x2f4
};
static_assert(__builtin_offsetof(UnkSlotOwner_l1b7158, mode) == 0x2f4, "layout");

template <typename T>
static T* NewZeroedArray(u32 n) {
    T* data = static_cast<T*>(AllocateArray(n * sizeof(T), 0x38));
    T* end = data + n;
    for (T* it = data; it != end; ++it)
        *it = T();
    return data;
}

void fn_71001b7158(UnkSlotOwner_l1b7158* self, u32 index) {
    u32 count = self->count;
    if (count == 0)
        return;
    if (self->slots[index].active)
        return;

    u32 n = count * 4;
    if (!self->slots[index].field_0x10)
        self->slots[index].field_0x10 = NewZeroedArray<UnkElem12_l1b7158>(n);
    if (!self->slots[index].field_0x20)
        self->slots[index].field_0x20 = NewZeroedArray<UnkElem12_l1b7158>(n);
    if (!self->slots[index].field_0x28)
        self->slots[index].field_0x28 = NewZeroedArray<UnkElem12_l1b7158>(n);
    if (!self->slots[index].field_0x30)
        self->slots[index].field_0x30 = NewZeroedArray<UnkElem8_l1b7158>(n);
    if (!self->slots[index].field_0x38)
        self->slots[index].field_0x38 = NewZeroedArray<UnkElem16_l1b7158>(n);

    if (self->mode == 2 || self->mode == 3) {
        if (!self->slots[index].field_0x18)
            self->slots[index].field_0x18 = NewZeroedArray<UnkElem12_l1b7158>(n);
        if (self->mode == 3 && !self->slots[index].field_0x40)
            self->slots[index].field_0x40 = NewZeroedArray<UnkElem16_l1b7158>(n);
    }

    if (!self->slots[index].field_0x0) {
        UnkObj_7100161b90* obj = nullptr;
        u32 stride;
        switch (self->mode) {
        case 2:
            stride = 0xf0;
            break;
        case 3:
            stride = 0x130;
            break;
        default:
            stride = 0xf0;
            break;
        }
        u32 objects = 1;
        fn_7100161960(&obj, count * stride, nullptr, &objects);
        self->slots[index].field_0x0 = obj;
    }
    if (!self->slots[index].field_0x8) {
        UnkObj_71001541a0* obj = nullptr;
        u32 objects = 1;
        fn_7100154020(&obj, g_unk_716e5546f4 * 2, &objects, g_unk_716e554700, 1, 2);
        self->slots[index].field_0x8 = obj;
    }
    self->slots[index].active = 1;
    ++g_unk_716e5546f0;
}
