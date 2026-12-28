// Unit 227, fn_710019ea5c: picks the entry named by the owner's id from a list held by its source
// object (the first entry when the id is empty) and hands it to fn_710019ebb4.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "types.h"

#include "../../../src/game_aca57c/UnkBufferString.h"

using base::global::CStrId;

struct UnkTU227Entry {
    const char* name;
};

struct UnkTU227Link {
    UnkTU227Entry* entry;
    UnkTU227Link* next;
};

struct UnkTU227ListHead {
    u64 pad_0x0;
    UnkTU227Link* first;
};

struct UnkTU227List {
    UnkTU227ListHead* head;
    u32 pad_0x8;
    s32 count;
};

struct UnkTU227Source {
    u8 pad_0x0[0x70];
    UnkTU227List* list;
    s32 kind;
};

struct UnkTU227Selector {
    u64 pad_0x0;
    CStrId id;
    u64 pad_0x10;
    UnkTU227Source* source;
};

void fn_710019ebb4(UnkTU227Selector* self, UnkTU227Entry* entry);

void fn_710019ea5c(UnkTU227Selector* self) {
    UnkTU227Source* source = self->source;
    if (!source || source->kind != 6)
        return;
    UnkTU227List* list = source->list;
    if (list->count < 1)
        return;
    if (self->id == CStrId::Empty()) {
        fn_710019ebb4(self, list->head->first->entry);
        return;
    }
    UnkTU227Link* link = list->head->first;
    while (link) {
        UnkTU227Entry* entry = link->entry;
        UnkBufferString<0x100, g_inline_string_256_allocator_vtable> name(entry->name);
        if (!CRntString_EqualsCString(name.Str(), self->id.Text())) {
            link = link->next;
        } else {
            fn_710019ebb4(self, entry);
            break;
        }
    }
}
