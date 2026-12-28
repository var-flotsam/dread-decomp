// Unit 268: finds the object an owner has in the table of its kind, or takes the next free one for it; nothing when
// the table or its objects are used up.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkOwnerInfo_l1ea0ec {
    u8 pad_0x0[0x1be];
    u8 field_0x1be;
};

struct UnkOwner_l1ea098 {
    u8 pad_0x0[0x78];
    UnkOwnerInfo_l1ea0ec* field_0x78;
};

struct UnkBoundTarget;

// An object and the owner that has it.
struct UnkSlotEntry_l1ea0ec {
    UnkBoundTarget* object;
    UnkOwner_l1ea098* owner;
};

struct UnkSlotTable_l1ea098 {
    u8 pad_0x0[8];
    UnkBoundTarget* field_0x8[4];
    u32 field_0x28;  // how many of field_0x8 are taken
    u8 pad_0x2c[0xc];
    UnkBoundTarget* field_0x38[10];
    u32 field_0x88;  // how many of field_0x38 are taken
    u8 pad_0x8c[4];
    UnkSlotEntry_l1ea0ec field_0x90[4];
    u32 field_0xd0;  // how many entries field_0x90 has
    u8 pad_0xd4[4];
    UnkSlotEntry_l1ea0ec field_0xd8[10];
    u32 field_0x178;  // how many entries field_0xd8 has
    bool field_0x17c;
};
static_assert(__builtin_offsetof(UnkSlotTable_l1ea098, field_0x88) == 0x88, "layout");
static_assert(__builtin_offsetof(UnkSlotTable_l1ea098, field_0xd0) == 0xd0, "layout");
static_assert(__builtin_offsetof(UnkSlotTable_l1ea098, field_0x17c) == 0x17c, "layout");

UnkBoundTarget* fn_71001ea0ec(UnkSlotTable_l1ea098* table, UnkOwner_l1ea098* owner) {
    if (owner->field_0x78->field_0x1be || table->field_0x17c) {
        UnkBoundTarget* found = nullptr;
        for (u32 i = 0; i < table->field_0x178 && !found; ++i) {
            if (table->field_0xd8[i].owner == owner)
                found = table->field_0xd8[i].object;
        }
        if (found)
            return found;
        if (table->field_0x178 < 10 && table->field_0x88 < 10) {
            UnkBoundTarget* object = table->field_0x38[table->field_0x88];
            ++table->field_0x88;
            if (object) {
                table->field_0xd8[table->field_0x178] = {object, owner};
                ++table->field_0x178;
            }
            return object;
        }
    } else if (table->field_0xd0 < 4 && table->field_0x28 < 4) {
        UnkBoundTarget* object = table->field_0x8[table->field_0x28];
        ++table->field_0x28;
        if (object) {
            table->field_0x90[table->field_0xd0] = {object, owner};
            ++table->field_0xd0;
        }
        return object;
    }
    return nullptr;
}
