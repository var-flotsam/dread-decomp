// Unit 215 (tools/tu_map.py): switches a slot of the table on (appending it to the active list) or off
// (moving the list's last entry into its place).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkSlotTable_b0238.h"
#include "types.h"

static_assert(sizeof(UnkSlot_b0238) == 0x84, "layout");

// NON_MATCHING(functional): Control flow differ from the original; behaves the same on every input tools/equiv_test.py --any-kind tried, with full coverage. Owes a match.
void fn_7100196784(UnkSlotTable_b0238* self, u32 index, bool enable) {
    u32& count = self->active_count;
    u32 link = self->slots[index].link;
    if (enable) {
        if (link != 0xffffffffu)
            return;
        self->active[count] = &self->slots[index];
        UnkSlot_b0238& slot = self->slots[index];
        slot.link = count;
        slot.active = 1;
        slot.field_0x81 = 1;
        slot.field_0x82 = 1;
        count++;
    } else {
        if (link == 0xffffffffu || link >= count)
            return;
        u32 last = --count;
        if (link < last) {
            UnkSlot_b0238* moved = self->active[last];
            self->active[link] = moved;
            moved->link = link;
        }
        self->slots[index].link = 0xffffffffu;
    }
    self->dirty_a = 1;
    self->dirty_b = 1;
}
