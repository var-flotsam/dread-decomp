// GUI::IDisplayObjectTrack unit: erases an 8-byte entry from an array by index, moving later entries down.
// Names and layouts are placeholders.
#include "types.h"

struct UnkEntry17dac {
    u64 field_0x0;
};

struct UnkEntryArray17dac {
    UnkEntry17dac* data;
    u32 count;  // 0x8
};

void fn_7100b17dac(UnkEntryArray17dac* self, const u32* index) {
    u32 start = *index;
    if (self->count > start) {
        for (UnkEntry17dac* it = &self->data[start]; it < &self->data[self->count - 1]; ++it)
            it[0] = it[1];
        --self->count;
    }
}
