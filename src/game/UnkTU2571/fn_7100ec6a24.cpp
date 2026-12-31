// Unit 2571: adds an amount to one of three counters, capped at its maximum, then notifies.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkTU2571.h"
#include "types.h"

void fn_7100ec6a24(UnkCounters2571* self, u32 index, u32 amount) {
    if (index > 2 || amount == 0)
        return;
    u32 value = self->values[index] + amount;
    const u32 max = index == 1 ? 999999000u : 999999u;
    if (__builtin_expect(max <= value, 0))
        value = max;
    self->values[index] = value;
    fn_7100ec6a6c(self, index);
}
