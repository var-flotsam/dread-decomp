// CStandaloneFXComponent's unit: moves an effect instance into the component's instance array at an index,
// moving the later instances up one place; at the end it appends instead.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "game/UnkFxInstance_ovb0103.h"
#include "types.h"

// Out of line: appends value, growing the array as needed.
void fn_7100815a20(UnkFxVector_ovb0103* self, UnkFxInstance_ovb0103* value);

void fn_710081588c(UnkFxVector_ovb0103* self, UnkFxInstance_ovb0103* value, u32 index) {
    if (index == self->count) {
        fn_7100815a20(self, value);
        return;
    }
    u32 n = self->count;
    u32 new_capacity = self->capacity;
    if (new_capacity <= n && self->step != 0)
        new_capacity = (n / self->step + 1) * self->step;
    fn_7100815758(self, new_capacity);
    for (u32 i = self->count - 1; i >= index;) {
        UnkFxInstance_ovb0103* e = &self->data[i];
        new (&e[1]) UnkFxInstance_ovb0103(static_cast<UnkFxInstance_ovb0103&&>(*e));
        fn_710081348c(reinterpret_cast<UnkStruct_710081348c*>(&self->data[i]));
        if (i-- == 0)
            break;
    }
    new (&self->data[index]) UnkFxInstance_ovb0103(static_cast<UnkFxInstance_ovb0103&&>(*value));
    ++self->count;
}
