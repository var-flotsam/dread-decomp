// Unit 211: writes one value into each slot of a table that a list of indices names.
// Inferred names, layouts and comments are unchecked unless marked.
#include "types.h"

struct UnkSlotTable_l1935f8 {
    u8 pad_0x0[0x18];
    u32* slots;  // 0x18

    void Set(u32 index, u32 value) { slots[index] = value; }
};

struct UnkSlotWriter_l1935f8 {
    u8 pad_0x0[0x8];
    UnkSlotTable_l1935f8* table;  // 0x8
    u32 value;                    // 0x10

    void Set(u32 index) { table->Set(index, value); }
};

void fn_71001935f8(UnkSlotWriter_l1935f8* self, const u32* indices, u32 count) {
    for (u32 i = 0; count != 0; ++i, --count)
        self->Set(indices[i]);
}
