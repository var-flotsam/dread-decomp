// Unit 2640: moves a 0x18-byte record (a file-path id, a word and a half-word) in at an index of an
// engine array, moving the later records up.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "../UnkUnit2601/UnkUnit2601_VecCopy_b56.h"
#include "game/UnkPathRecordArray_lffbc64.h"
#include "types.h"

struct UnkPathRecord_lffbe40;
struct UnkPathRecordArray_lffbe40;

// The array's reserve, out of line (the same code as unit 2601's).
static inline void Reserve_lffbe40(UnkPathRecordArray_lffbc64* self, u32 n) {
    fn_7100f86020(reinterpret_cast<UnkPathRecordVec_b56*>(self), n);
}

void fn_7100ffbe40(UnkPathRecordArray_lffbe40* array, UnkPathRecord_lffbe40* record, u32 index) {
    auto* self = reinterpret_cast<UnkPathRecordArray_lffbc64*>(array);
    auto* value = reinterpret_cast<UnkPathRecord_lffbc64*>(record);
    u32 n = self->count;
    u32 capacity = self->capacity;
    if (n == index) {
        if (capacity <= n && self->step != 0)
            capacity = (index / self->step + 1) * self->step;
        // A capacity that does not grow past the index hangs, as in the original.
        if ((s32)capacity <= (s32)index)
            for (;;) {
            }
        Reserve_lffbe40(self, capacity);
        new (&self->data[self->count]) UnkPathRecord_lffbc64(static_cast<UnkPathRecord_lffbc64&&>(*value));
    } else {
        if (capacity <= n && self->step != 0)
            capacity = (n / self->step + 1) * self->step;
        Reserve_lffbe40(self, capacity);
        for (u32 i = self->count - 1; i >= index; --i) {
            UnkPathRecord_lffbc64* q = &self->data[i];
            new (q + 1) UnkPathRecord_lffbc64(static_cast<UnkPathRecord_lffbc64&&>(*q));
            self->data[i].~UnkPathRecord_lffbc64();
            if (i == 0)
                break;
        }
        new (&self->data[index]) UnkPathRecord_lffbc64(static_cast<UnkPathRecord_lffbc64&&>(*value));
    }
    ++self->count;
}
