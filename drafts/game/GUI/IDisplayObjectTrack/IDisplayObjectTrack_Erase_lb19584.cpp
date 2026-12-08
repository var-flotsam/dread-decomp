// GUI::IDisplayObjectTrack: erases a pointer entry from an array by index, later entries moved down one.
// Names and layouts are placeholders.
#include "types.h"

struct UnkPtrArray1671 {
    void** data;
    u32 count;  // 0x8
};

void fn_7100b19584(UnkPtrArray1671* self, const u32* index) {
    u32 i = *index;
    if (self->count > i) {
        for (void** it = &self->data[i]; it < &self->data[self->count - 1]; ++it)
            it[0] = it[1];
        --self->count;
    }
}
