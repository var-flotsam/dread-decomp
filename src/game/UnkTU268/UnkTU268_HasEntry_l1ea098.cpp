// Unit 268: tests whether an owner already has an entry in a slot table.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkOwnerInfo_l1ea098 {
    u8 pad_0x0[0x1be];
    bool field_0x1be;
};

struct UnkOwner_l1ea098 {
    u8 pad_0x0[0x78];
    UnkOwnerInfo_l1ea098* field_0x78;
};

struct UnkSlotEntry_l1ea098 {
    void* field_0x0;
    UnkOwner_l1ea098* field_0x8;
};

struct UnkSlotTable_l1ea098 {
    u8 pad_0x0[0xd8];
    UnkSlotEntry_l1ea098 entries[10];
    u32 count;
    bool field_0x17c;
};
static_assert(__builtin_offsetof(UnkSlotTable_l1ea098, count) == 0x178);
static_assert(__builtin_offsetof(UnkSlotTable_l1ea098, field_0x17c) == 0x17c);

bool fn_71001ea098(UnkSlotTable_l1ea098* table, UnkOwner_l1ea098* owner) {
    bool found = false;
    if (owner->field_0x78->field_0x1be || table->field_0x17c) {
        if (table->count != 0) {
            u64 i = 0;
            do {
                if (table->entries[i].field_0x8 == owner)
                    found = true;
                i++;
            } while (i < table->count && !found);
        }
    }
    return found;
}
