// Unit 268: pairs the argument with the next free object of one of the table's two lists and gives that object; the
// list of ten is searched for an earlier pair first. Null when the entries or the objects are used up.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkTU268.h"
#include "types.h"

UnkBoundTarget* fn_71001ea0ec(UnkSlotTable_l1ea098* table, UnkOwner_l1ea098* owner) {
    if (owner->field_0x78->field_0x1be || table->field_0x17c) {
        UnkBoundTarget* found = nullptr;
        for (u32 i = 0; i < table->field_0x178 && !found; ++i) {
            if (table->field_0xd8[i].field_0x8 == owner)
                found = table->field_0xd8[i].field_0x0;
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
