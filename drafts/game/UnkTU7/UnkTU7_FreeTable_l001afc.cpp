// Unit 7: frees a global table of owned entries, then the table and a buffer of the object.
// Names and layouts are placeholders.
#include "game/UnkTU9.h"
#include "types.h"

struct UnkEntry_001afc {
    void* data;
};

struct UnkTable_001afc {
    s32 count;
    s32 field_0x4;
    UnkEntry_001afc** items;

    void Clear() {
        for (s32 i = 0; i < count; i++) {
            fn_7100002cd0(items[i]->data);
            fn_7100002cd0(items[i]);
        }
        if (items) {
            count = 0;
            field_0x4 = 0;
            fn_7100002cd0(items);
            items = nullptr;
        }
    }
};

struct UnkOwner_001afc {
    u8 pad_0x0[8];
    void* buffer;
};

extern UnkTable_001afc g_unk_7101a19008;

void fn_7100001afc(UnkOwner_001afc* self) {
    g_unk_7101a19008.Clear();
    if (self->buffer)
        fn_7100002cd0(self->buffer);
}
