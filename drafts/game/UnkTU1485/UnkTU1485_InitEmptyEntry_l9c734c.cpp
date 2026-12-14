// UnkTU1485: constructor that appends one entry (the empty string id, flag set) to its entry array.
// Names and layouts are placeholders.
#include <new>

#include "base/global/CStrId.h"
#include "types.h"

using base::global::CStrId;

extern char g_unk_7101a88c10[];

struct UnkEntry_l9c734c {
    CStrId id;
    bool flag;
};

struct UnkObject_l9c734c {
    void* vtable;
    u8 pad_0x8[0x44];
    u32 count;
    UnkEntry_l9c734c entries[1];
};

void fn_71009c5a24(UnkObject_l9c734c* self);

void fn_71009c734c(UnkObject_l9c734c* self) {
    fn_71009c5a24(self);
    self->vtable = g_unk_7101a88c10 + 0x10;
    CStrId id = CStrId::Empty();
    new (&self->entries[self->count].id) CStrId(id);
    self->entries[self->count].flag = true;
    self->count++;
}
