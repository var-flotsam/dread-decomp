// The CFXPool::CDefinition unit: moves a file-path entry (a file-path id and a word) in at an index
// of the unit's engine array, moving the later entries up.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CRntVector.h"
#include "game/UnkFXPathRecordArray_l04fae4.h"
#include "game/UnkTU2200.h"
#include "types.h"

// The array's reserve, out of line.
static inline void Reserve_l04fc9c(UnkFXPathRecordArray_l04fae4* self, u32 n) {
    fn_7100c8c210(reinterpret_cast<base::global::CRntVector<UnkFXPathEntry_b0068>*>(self), n);
}

struct UnkFXPathRecordArray_l04fc9c;
struct UnkFXPathRecord_l04fc9c;

void fn_710104fc9c(UnkFXPathRecordArray_l04fc9c* array, UnkFXPathRecord_l04fc9c* record, u32 index) {
    UnkFXPathRecordArray_l04fae4* self = reinterpret_cast<UnkFXPathRecordArray_l04fae4*>(array);
    UnkFXPathRecord_l04fae4* value = reinterpret_cast<UnkFXPathRecord_l04fae4*>(record);
    u32 n = self->count;
    u32 capacity = self->capacity;
    if (n == index) {
        if (capacity <= n && self->step != 0)
            capacity = (index / self->step + 1) * self->step;
        // A capacity that does not grow past the index hangs, as in the original.
        if ((s32)capacity <= (s32)index)
            for (;;) {
            }
        Reserve_l04fc9c(self, capacity);
        UnkFXPathRecord_l04fae4* end = self->data + self->count;
        new (end) UnkFXPathRecord_l04fae4(static_cast<UnkFXPathRecord_l04fae4&&>(*value));
    } else {
        if (capacity <= n && self->step != 0)
            capacity = (n / self->step + 1) * self->step;
        Reserve_l04fc9c(self, capacity);
        for (u32 i = self->count - 1; i >= index; --i) {
            UnkFXPathRecord_l04fae4* q = &self->data[i];
            new (q + 1) UnkFXPathRecord_l04fae4(static_cast<UnkFXPathRecord_l04fae4&&>(*q));
            self->data[i].~UnkFXPathRecord_l04fae4();
            if (i == 0)
                break;
        }
        new (&self->data[index]) UnkFXPathRecord_l04fae4(static_cast<UnkFXPathRecord_l04fae4&&>(*value));
    }
    ++self->count;
}
