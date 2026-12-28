// Unit 243: activates one slot of an object that draws quads, creating the slot's zeroed per-corner arrays and its
// two pooled buffers, and counts the active slots.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CRntVector.h"
#include "game/UnkTU174.h"
#include "game/UnkTU182.h"
#include "types.h"

extern u32 g_unk_716e5546f4;
extern void* g_unk_716e554700;
extern s32 g_unk_716e5546f0;

struct UnkVec2_l1b7158 {
    f32 x, y;

    UnkVec2_l1b7158() : x(0.0f), y(0.0f) {}
};

struct UnkVec3_l1b7158 {
    f32 x, y, z;

    UnkVec3_l1b7158() : x(0.0f), y(0.0f), z(0.0f) {}
};

struct UnkVec4_l1b7158 {
    f32 x, y, z, w;

    UnkVec4_l1b7158() : x(0.0f), y(0.0f), z(0.0f), w(0.0f) {}
};

// How many buffers to create.
struct UnkBufferCount_l1b7158 {
    alignas(8) u32 value;

    UnkBufferCount_l1b7158(u32 count) : value(count) {}
    UnkBufferCount_l1b7158(const UnkBufferCount_l1b7158& other) : value(other.value) {}
};

struct UnkSlot_l1b7158 {
    UnkObj_7100161b90* vertices;
    UnkObj_71001541a0* indices;     // 0x8
    UnkVec3_l1b7158* field_0x10;
    UnkVec3_l1b7158* field_0x18;    // modes 2 and 3 only
    UnkVec3_l1b7158* field_0x20;
    UnkVec3_l1b7158* field_0x28;
    UnkVec2_l1b7158* field_0x30;
    UnkVec4_l1b7158* field_0x38;
    UnkVec4_l1b7158* field_0x40;    // mode 3 only
    u8 pad_0x48[0x4c - 0x48];
    bool active;  // 0x4c
    u8 pad_0x4d[0x50 - 0x4d];
};
static_assert(sizeof(UnkSlot_l1b7158) == 0x50, "UnkSlot_l1b7158 layout");

struct UnkSlotOwner_l1b7158 {
    u8 pad_0x0[0x1dc];
    u32 quad_count;            // 0x1dc
    UnkSlot_l1b7158 slots[2];  // 0x1e0
    u8 pad_0x280[0x2f4 - 0x280];
    u32 mode;  // 0x2f4
};
static_assert(__builtin_offsetof(UnkSlotOwner_l1b7158, mode) == 0x2f4, "UnkSlotOwner_l1b7158 layout");

template <typename T>
static inline T* NewArray(u32 count) {
    return new (AllocateArray(count * sizeof(T), 0x38)) T[count];
}

static inline void CreateVertices(UnkObj_7100161b90** out, u32 size, UnkBufferCount_l1b7158 count) {
    fn_7100161960(out, size, nullptr, &count.value);
}

static inline void CreateIndices(UnkObj_71001541a0** out, void* data, u32 size, UnkBufferCount_l1b7158 count) {
    fn_7100154020(out, size, &count.value, data, 1, 2);
}

// Creates the arrays the slot does not have yet, one element per corner.
static inline void CreateArrays(UnkSlotOwner_l1b7158* self, u64 slot, u32 corners) {
    if (!self->slots[slot].field_0x10)
        self->slots[slot].field_0x10 = NewArray<UnkVec3_l1b7158>(corners);
    if (!self->slots[slot].field_0x20)
        self->slots[slot].field_0x20 = NewArray<UnkVec3_l1b7158>(corners);
    if (!self->slots[slot].field_0x28)
        self->slots[slot].field_0x28 = NewArray<UnkVec3_l1b7158>(corners);
    if (!self->slots[slot].field_0x30)
        self->slots[slot].field_0x30 = NewArray<UnkVec2_l1b7158>(corners);
    if (!self->slots[slot].field_0x38)
        self->slots[slot].field_0x38 = NewArray<UnkVec4_l1b7158>(corners);
    if ((self->mode == 2 || self->mode == 3) && !self->slots[slot].field_0x18)
        self->slots[slot].field_0x18 = NewArray<UnkVec3_l1b7158>(corners);
    if (self->mode == 3 && !self->slots[slot].field_0x40)
        self->slots[slot].field_0x40 = NewArray<UnkVec4_l1b7158>(corners);
}

// Creates the pooled buffers the slot does not have yet.
static inline void CreateBuffers(UnkSlotOwner_l1b7158* self, u64 slot, u32 quads) {
    if (!self->slots[slot].vertices) {
        UnkObj_7100161b90* vertices = nullptr;
        u32 size;
        switch (self->mode) {
        case 2:
            size = quads * 0xf0;
            break;
        case 3:
            size = quads * 0x130;
            break;
        default:
            size = quads * 0xf0;
            break;
        }
        CreateVertices(&vertices, size, 1);
        self->slots[slot].vertices = vertices;
    }
    if (!self->slots[slot].indices) {
        UnkObj_71001541a0* indices = nullptr;
        CreateIndices(&indices, g_unk_716e554700, g_unk_716e5546f4 * 2, 1);
        self->slots[slot].indices = indices;
    }
}

void fn_71001b7158(UnkSlotOwner_l1b7158* self, u32 index) {
    const u64 slot = index;
    const u32 quads = self->quad_count;
    if (quads == 0 || self->slots[slot].active)
        return;
    CreateArrays(self, slot, quads * 4);
    CreateBuffers(self, slot, quads);
    self->slots[slot].active = true;
    ++g_unk_716e5546f0;
}
