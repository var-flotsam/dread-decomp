// CFixedDynamicSmartLinkRule's unit: erases the value an element pointer names from the array in
// UnkNavRuleValues_A1_b75.h, moving later values down one, and returns the pointer to the value now at that position.
// The values move as the 0x50-byte entries CFixedDynamicSmartLinkRule_PushBack.cpp appends.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "UnkNavRuleValues_A1_b75.h"
#include "game/navmesh/CFixedDynamicSmartLinkRule.h"
#include "types.h"

struct UnkSmartLinkEntry {
    u32 field_0x0;
    u32 field_0x4;
    u32 field_0x8;
    u32 field_0xc;
    void* data;  // 0x10
    u32 count;   // 0x18
    u32 capacity;
    u32 step;    // 0x20
    bool field_0x24;
    u32 flags;   // 0x28
    void* allocator;  // 0x30
    u8 field_0x38[0x15];

    // CLEANUP(steering): fixed-store: the last 0x15 bytes move as one block
    UnkSmartLinkEntry(UnkSmartLinkEntry&& o)
        : field_0x0(o.field_0x0), field_0x4(o.field_0x4), field_0x8(o.field_0x8),
          field_0xc(o.field_0xc), data(o.data), count(o.count), capacity(o.capacity),
          step(o.step), field_0x24(o.field_0x24), flags(o.flags), allocator(o.allocator) {
        o.data = nullptr;
        o.count = 0;
        o.capacity = 0;
        __builtin_memcpy(field_0x38, o.field_0x38, sizeof(field_0x38));
    }
};

struct UnkSmartLinkEntryArray {
    UnkSmartLinkEntry* data;
    u32 count;
    u32 capacity;
    u32 step;
};

// Destroys the entry at `index` and moves the later ones down.
// CLEANUP(steering): fixed-store: the entry's move copies its last bytes as one block
static inline void EraseEntry(UnkSmartLinkEntryArray* self, u32 index) {
    fn_710026ead0(&self->data[index]);
    for (u64 i = index; i < self->count - 1; ++i) {
        UnkSmartLinkEntry* src = &self->data[i] + 1;
        new (src - 1) UnkSmartLinkEntry(static_cast<UnkSmartLinkEntry&&>(*src));
        fn_710026ead0(&self->data[i] + 1);
    }
    self->count = self->count - 1;
}

// CLEANUP(steering): fixed-store: the entry's move copies its last bytes as one block
UnkNavRuleValue_A1_b75* fn_7100273bb0(UnkNavRuleValues_A1_b75* self, UnkNavRuleValue_A1_b75* it) {
    u32 index = (u32)(it - self->data);
    if (index < self->count)
        EraseEntry(reinterpret_cast<UnkSmartLinkEntryArray*>(self), index);
    return &self->data[index];
}
