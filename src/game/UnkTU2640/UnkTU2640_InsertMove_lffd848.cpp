// Unit 2640: moves a 0x50-byte record (a word, an array of file-path records and a block of settings) in at
// an index of an engine array, moving the later records up.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "../UnkUnit2601/UnkUnit2601_VecCopy_b56.h"
#include "game/UnkElement_7100ffd5e0.h"
#include "game/UnkRecord50Array.h"
#include "types.h"

struct UnkRecord50_lffd848;
struct UnkRecord50Array_lffd848;  // a UnkRecord50Array

// The array's reserve, out of line (the same code as unit 2601's).
static inline void Reserve_lffd848(UnkRecord50Array<UnkElement_7100ffd5e0>* self, u32 n) {
    fn_7100f85d24(reinterpret_cast<UnkRecord50Vec_b56*>(self), n);
}

void fn_7100ffd848(UnkRecord50Array_lffd848* array, UnkRecord50_lffd848* record, u32 index) {
    auto* value = reinterpret_cast<UnkElement_7100ffd5e0*>(record);
    auto* self = reinterpret_cast<UnkRecord50Array<UnkElement_7100ffd5e0>*>(array);
    u32 n = self->count;
    u32 capacity = self->capacity;
    if (n == index) {
        if (capacity <= n && self->step != 0)
            capacity = (index / self->step + 1) * self->step;
        // A capacity that does not grow past the index hangs, as in the original.
        if ((s32)capacity <= (s32)index)
            for (;;) {
            }
        Reserve_lffd848(self, capacity);
        new (&self->data[self->count]) UnkElement_7100ffd5e0(static_cast<UnkElement_7100ffd5e0&&>(*value));
    } else {
        if (capacity <= n && self->step != 0)
            capacity = (n / self->step + 1) * self->step;
        Reserve_lffd848(self, capacity);
        for (u32 i = self->count - 1; i >= index; --i) {
            UnkElement_7100ffd5e0* q = &self->data[i];
            new (q + 1) UnkElement_7100ffd5e0(static_cast<UnkElement_7100ffd5e0&&>(*q));
            self->data[i].~UnkElement_7100ffd5e0();
            if (i == 0)
                break;
        }
        new (&self->data[index]) UnkElement_7100ffd5e0(static_cast<UnkElement_7100ffd5e0&&>(*value));
    }
    ++self->count;
}
