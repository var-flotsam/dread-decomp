// base::tunable::CTunable's unit: finds the 0x160-byte record named `id` in a growable array, or
// appends a new one (zeroed, then constructed by fn_7100133e28) and names it `id`.
// Names and layouts are placeholders.
#include <string.h>

#include "base/global/CStrId.h"
#include "types.h"

using base::global::CStrId;

struct UnkIdsInlineString_l133e28;
void fn_7100133e28(UnkIdsInlineString_l133e28* self);
void fn_7100133cf0(char* p0, u32 p1);  // reserves room for that many records

struct UnkNamedRecord_l1331a8 {
    CStrId id;
    u8 pad_0x8[0x158];
};

struct UnkNamedRecordArray_l1331a8 {
    UnkNamedRecord_l1331a8* data;
    u32 count;

    // The record named `key`, or the end when there is none.
    UnkNamedRecord_l1331a8* Find(CStrId key) {
        UnkNamedRecord_l1331a8* end = &data[count];
        for (UnkNamedRecord_l1331a8* it = data; it != end; ++it) {
            if (it->id == key)
                return it;
        }
        return end;
    }
};

UnkNamedRecord_l1331a8* fn_71001331a8(UnkNamedRecordArray_l1331a8* self, const CStrId* id) {
    UnkNamedRecord_l1331a8* found = self->Find(*id);
    if (&self->data[self->count] == found)
        found = nullptr;
    if (found)
        return found;

    u32 n = self->count + 1;
    fn_7100133cf0(reinterpret_cast<char*>(self), n);
    for (u32 i = self->count; i < n; ++i) {
        UnkNamedRecord_l1331a8* record = &self->data[i];
        memset(record, 0, sizeof(*record));
        fn_7100133e28(reinterpret_cast<UnkIdsInlineString_l133e28*>(record));
    }
    self->count = n;
    UnkNamedRecord_l1331a8* last = &self->data[n];
    UnkNamedRecord_l1331a8* record = n ? &last[-1] : last;
    record->id = *id;
    return record;
}
