// Unit 2571: adds an amount to one of three counters, capped at its maximum, then notifies.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkTU2571.h"
#include "types.h"

// NON_MATCHING(functional): Operations differ from the original; behaves the same on every input tools/equiv_test.py --any-kind tried, with full coverage. Owes a match.
void fn_7100ec6a24(UnkCounters2571* self, u32 index, u32 amount) {
    if (index > 2 || amount == 0)
        return;
    u32 max = index == 1 ? 999999000u : 999999u;
    u32 value = self->Get(index) + amount;
    self->values[index] = max > value ? value : max;
    fn_7100ec6a6c(self, index);
}
