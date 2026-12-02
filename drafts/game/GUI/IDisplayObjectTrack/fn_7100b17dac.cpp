// GUI::IDisplayObjectTrack unit: erases an 8-byte entry from an array by index, moving later entries down.
// Names and layouts are placeholders.
#include "types.h"

struct UnkEntry17dac {
    u64 field_0x0;
    UnkEntry17dac& operator=(const UnkEntry17dac& other) {
        field_0x0 = other.field_0x0;
        return *this;
    }
};

struct UnkEntryArray17dac {
    UnkEntry17dac* data;
    u32 count;  // 0x8

    UnkEntry17dac& At(u32 i) { return data[i]; }
    void EraseAt(u32 index) {
        if (index < count) {
            for (u32 i = index; i < count - 1; ++i)
                At(i) = At(i + 1);
            --count;
        }
    }
};

void fn_7100b17dac(UnkEntryArray17dac* self, const u32* index) {
    self->EraseAt(*index);
}
