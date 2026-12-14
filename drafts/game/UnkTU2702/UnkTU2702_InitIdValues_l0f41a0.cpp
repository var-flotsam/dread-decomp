// UnkTU2702 (CAIComponent unit): builds a table of ten (string id, value) pairs, all empty, then copies up to
// ten given pairs into it in order (a longer list is ignored). Names and layouts are placeholders.
#include "base/global/CStrId.h"
#include "types.h"

using base::global::CStrId;

struct UnkIdValue_l0f41a0 {
    CStrId id;
    u32 value;
};

struct UnkIdValueTable_l0f41a0 {
    UnkIdValue_l0f41a0 entries[10];
};

void fn_71010f41a0(UnkIdValueTable_l0f41a0* self, const UnkIdValue_l0f41a0* items, u64 count) {
    for (UnkIdValue_l0f41a0& entry : self->entries)
        new (&entry.id) CStrId();
    if ((u32)count > 10)
        return;
    u32 i = 0;
    for (const UnkIdValue_l0f41a0* it = items; it != items + count; ++it) {
        CStrId id(it->id);
        u32 value = it->value;
        self->entries[i].id = id;
        self->entries[i].value = value;
        ++i;
    }
}
