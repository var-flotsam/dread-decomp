// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct Unk0_710006d9bc {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual void vf_0x38();
    virtual void vf_0x40();
    virtual void vf_0x48(void* ptr);
};

struct UnkInputEntry_710006d9bc {
    void* field_0x0;  // 0x0
    u32 field_0x8;  // 0x8
    u32 field_0xc;  // 0xc
    u32 field_0x10;  // 0x10
    u8 field_0x14;  // 0x14
    u32 field_0x18;  // 0x18
    Unk0_710006d9bc* field_0x20;  // 0x20
};

struct UnkInputEntryMap_710006d9bc {
    UnkInputEntry_710006d9bc* field_0x0;  // 0x0
    u32* field_0x8;  // 0x8
    u32 field_0x10;  // 0x10
};

static inline void FreeEntry(UnkInputEntry_710006d9bc& entry) {
    if (entry.field_0x0 != nullptr) {
        entry.field_0x8 = 0;
        entry.field_0x20->vf_0x48(entry.field_0x0);
        entry.field_0xc = 0;
    }
}

static inline void MoveEntry(UnkInputEntry_710006d9bc& dst, UnkInputEntry_710006d9bc& src) {
    dst.field_0x0 = src.field_0x0;
    dst.field_0x8 = src.field_0x8;
    dst.field_0xc = src.field_0xc;
    dst.field_0x10 = src.field_0x10;
    dst.field_0x14 = src.field_0x14;
    dst.field_0x18 = src.field_0x18;
    dst.field_0x20 = src.field_0x20;
    src.field_0x0 = nullptr;
    src.field_0x8 = 0;
    src.field_0xc = 0;
}

// The map and its entries as the caller that declares this function names them
// (src/base/input/UnkInputMap_Remove_b67a1.cpp, where an entry is 0x28 bytes it does not read).
struct UnkInputEntryMap_b67a1;
struct UnkInputEntry_b67a1;

// Removes the entry `at` points to: frees its array, moves the last entry and its key into its place.
// Returns the entry now at that position.
UnkInputEntry_b67a1* fn_710006d9bc(UnkInputEntryMap_b67a1* map, UnkInputEntry_b67a1* at) {
    UnkInputEntryMap_710006d9bc* self = reinterpret_cast<UnkInputEntryMap_710006d9bc*>(map);
    UnkInputEntry_710006d9bc* it = reinterpret_cast<UnkInputEntry_710006d9bc*>(at);
    u64 index = static_cast<u32>(it - self->field_0x0);
    FreeEntry(self->field_0x0[index]);
    if (static_cast<u32>(index) != self->field_0x10 - 1) {
        MoveEntry(self->field_0x0[index], self->field_0x0[self->field_0x10 - 1]);
        FreeEntry(self->field_0x0[self->field_0x10 - 1]);
        self->field_0x8[index] = self->field_0x8[self->field_0x10 - 1];
    }
    --self->field_0x10;
    return reinterpret_cast<UnkInputEntry_b67a1*>(&self->field_0x0[index]);
}
