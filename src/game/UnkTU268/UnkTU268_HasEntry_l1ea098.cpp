// Unit 268: tests whether an owner already has an entry in a slot table.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkTU268.h"
#include "types.h"

bool fn_71001ea098(UnkSlotTable_l1ea098* table, UnkOwner_l1ea098* owner) {
    bool found = false;
    if (owner->field_0x78->field_0x1be || table->field_0x17c) {
        if (table->field_0x178 != 0) {
            u64 i = 0;
            do {
                if (table->field_0xd8[i].field_0x8 == owner)
                    found = true;
                i++;
            } while (i < table->field_0x178 && !found);
        }
    }
    return found;
}
