// Unit 268: tests whether an owner already has an entry in a slot table.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkOwnerInfo {
    u8 pad_0x0[0x1be];
    u8 field_0x1be;
};

struct UnkOwner {
    u8 pad_0x0[0x78];
    UnkOwnerInfo* field_0x78;
};

struct UnkSlotEntry {
    void* field_0x0;
    UnkOwner* field_0x8;
};

struct UnkSlotTable {
    u8 pad_0x0[0xd8];
    UnkSlotEntry large[10];
    u32 largeCount;
    u8 largeFlag;
};
static_assert(__builtin_offsetof(UnkSlotTable, largeCount) == 0x178);
static_assert(__builtin_offsetof(UnkSlotTable, largeFlag) == 0x17c);

bool fn_71001ea098(UnkSlotTable* table, UnkOwner* owner) {
    if (owner->field_0x78->field_0x1be == 0 && table->largeFlag == 0)
        return false;
    u32 count = table->largeCount;
    if (count == 0)
        return false;
    bool found = false;
    u64 i = 0;
    do {
        found |= table->large[i].field_0x8 == owner;
        i++;
    } while (i < count && !found);
    return found;
}
