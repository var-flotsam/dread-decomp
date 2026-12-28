// UnkTU2732 (tools/tu_map.py unit 2732): the constructor of an object holding an empty pooled
// array (allocator flags 0x13), 60 cleared slots and a few settings.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CRntVector.h"
#include "game/UnkTU2732.h"
#include "types.h"

namespace {

// The pooled array and what comes before it.
struct UnkHeader_l19aee8 {
    char* vtable;
    u32 field_0x8;
    void* data;       // 0x10
    u32 count;        // 0x18
    u32 capacity;     // 0x1c
    base::IAllocator* allocator;  // 0x20
    u32 flags;        // 0x28

    explicit UnkHeader_l19aee8(u32 flags)
        : vtable(g_unk_7101cb5328 + 0x10), field_0x8(0), data(nullptr), count(0), capacity(0),
          allocator(GetDefaultAllocator()), flags(flags) {}
};

struct UnkSlot_l19aee8 {
    u32 field_0x0;
    u32 field_0x4;
    u32 field_0x8;
    f32 field_0xc[32];
    u32 field_0x8c;

    UnkSlot_l19aee8() : field_0x0(0), field_0x4(0), field_0x8(0), field_0x8c(0xfe) {
        for (f32& value : field_0xc)
            value = 0.0f;
    }
};
static_assert(sizeof(UnkSlot_l19aee8) == 0x90, "UnkSlot_l19aee8 layout");

struct UnkObject_l19aee8 {
    UnkHeader_l19aee8 header;
    UnkSlot_l19aee8 slots[60];  // 0x30
    u32 field_0x21f0;
    bool field_0x21f4;
    f32 field_0x21f8;
    f32 field_0x21fc;
    bool field_0x2200;

    UnkObject_l19aee8()
        : header(0x13), field_0x21f0(0), field_0x21f4(true), field_0x21f8(0.0f), field_0x21fc(60.0f),
          field_0x2200(false) {}
};
static_assert(__builtin_offsetof(UnkObject_l19aee8, field_0x21f0) == 0x21f0, "UnkObject_l19aee8 layout");

}  // namespace

// The object's constructor.
void fn_710119aee8(void* self) {
    new (self) UnkObject_l19aee8();
}
