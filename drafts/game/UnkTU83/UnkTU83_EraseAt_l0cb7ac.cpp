// Unit 83: erase the 12-byte entry an index iterator names, the later entries moved down one.
// Names and layouts are placeholders.
#include "base/UnkEntry108.h"
#include "types.h"

struct UnkEntryStorage;

struct UnkEntryArray83 {
    UnkEntryStorage* storage;
    u32 count;  // 0x8

    UnkEntry108* Data() { return reinterpret_cast<UnkEntry108*>(storage); }
};

static inline void EraseAt(UnkEntryArray83* self, UnkEntry108* data, u32 index) {
    if (index < self->count) {
        for (u64 i = index; i < self->count - 1; ++i, data = self->Data())
            data[i] = data[i + 1];
        --self->count;
    }
}

void fn_71000cb7ac(UnkEntryArray83* self, const u32* it) {
    UnkEntryStorage* storage = self->storage;
    u64 offset = (u64)*it * sizeof(UnkEntry108);
    UnkEntry108* position = reinterpret_cast<UnkEntry108*>(reinterpret_cast<char*>(storage) + offset);
    UnkEntry108* data = reinterpret_cast<UnkEntry108*>(storage);
    EraseAt(self, data, (u32)(position - data));
}
