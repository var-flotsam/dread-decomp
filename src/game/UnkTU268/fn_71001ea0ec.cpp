// Unit 268: finds or hands out a pooled object for an owner from a slot table.
// Names and layouts are placeholders.
#include "types.h"

struct UnkOwnerInfo_l1ea0ec {
    u8 pad_0x0[0x1be];
    u8 field_0x1be;
};

struct UnkOwner_l1ea0ec {
    u8 pad_0x0[0x78];
    UnkOwnerInfo_l1ea0ec* field_0x78;
};

struct UnkSlotEntry_l1ea0ec {
    void* field_0x0;
    UnkOwner_l1ea0ec* field_0x8;
};

struct UnkSlotTable_l1ea0ec {
    u8 pad_0x0[8];
    void* smallPool[4];
    u32 smallNext;
    u8 pad_0x2c[0x38 - 0x2c];
    void* largePool[10];
    u32 largeNext;
    u8 pad_0x8c[0x90 - 0x8c];
    UnkSlotEntry_l1ea0ec smallEntries[4];
    u32 smallCount;
    u8 pad_0xd4[0xd8 - 0xd4];
    UnkSlotEntry_l1ea0ec largeEntries[10];
    u32 largeCount;
    u8 largeFlag;
};
static_assert(__builtin_offsetof(UnkSlotTable_l1ea0ec, smallNext) == 0x28);
static_assert(__builtin_offsetof(UnkSlotTable_l1ea0ec, largeNext) == 0x88);
static_assert(__builtin_offsetof(UnkSlotTable_l1ea0ec, smallCount) == 0xd0);
static_assert(__builtin_offsetof(UnkSlotTable_l1ea0ec, largeCount) == 0x178);
static_assert(__builtin_offsetof(UnkSlotTable_l1ea0ec, largeFlag) == 0x17c);

// NON_MATCHING(functional): Operations differ from the original; behaves the same on every input tools/equiv_test.py --any-kind tried, with full coverage. Owes a match.
void* fn_71001ea0ec(UnkSlotTable_l1ea0ec* table, UnkOwner_l1ea0ec* owner) {
    if (owner->field_0x78->field_0x1be != 0 || table->largeFlag != 0) {
        u32 count = table->largeCount;
        if (count != 0) {
            void* found = nullptr;
            u64 i = 0;
            do {
                found = table->largeEntries[i].field_0x8 == owner ? table->largeEntries[i].field_0x0 : nullptr;
                i++;
            } while (found == nullptr && i < count);
            if (found != nullptr)
                return found;
            if (count > 9)
                return nullptr;
        }
        u32 next = table->largeNext;
        if (next > 9)
            return nullptr;
        void* obj = table->largePool[next];
        table->largeNext = next + 1;
        if (obj == nullptr)
            return obj;
        table->largeEntries[count].field_0x0 = obj;
        table->largeEntries[count].field_0x8 = owner;
        table->largeCount++;
        return obj;
    }
    u32 count = table->smallCount;
    if (count > 3)
        return nullptr;
    u32 next = table->smallNext;
    if (next > 3)
        return nullptr;
    void* obj = table->smallPool[next];
    table->smallNext = next + 1;
    if (obj == nullptr)
        return obj;
    table->smallEntries[count].field_0x0 = obj;
    table->smallEntries[count].field_0x8 = owner;
    table->smallCount++;
    return obj;
}
