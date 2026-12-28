// Unit 7: frees every entry of a global table (its data, then the entry), the table's storage and a
// buffer of the object.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkTU9.h"
#include "types.h"

struct UnkEntry_001afc {
    void* data;
};

struct UnkTable_001afc {
    s32 count;
    s32 capacity;
    UnkEntry_001afc** items;

    void Free() {
        if (items) {
            count = 0;
            capacity = 0;
            fn_7100002cd0(items);
            items = nullptr;
        }
    }
};

struct UnkOwner_001afc {
    void* field_0x0;
    void* buffer;
};

__attribute__((visibility("hidden"))) extern UnkTable_001afc* g_unk_7101a19008;

void fn_7100001afc(UnkOwner_001afc* self) {
    for (s32 i = 0; i < g_unk_7101a19008->count; ++i) {
        fn_7100002cd0(g_unk_7101a19008->items[i]->data);
        fn_7100002cd0(g_unk_7101a19008->items[i]);
    }
    g_unk_7101a19008->Free();
    if (self->buffer)
        fn_7100002cd0(self->buffer);
}
