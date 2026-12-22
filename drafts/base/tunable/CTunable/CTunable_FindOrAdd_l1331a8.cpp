// base::tunable::CTunable's unit: finds the 0x160-byte record named `id` in a growable array, or appends a
// new one (zeroed, then constructed by fn_7100133e28) and names it `id`. Names and layouts are placeholders.
#include <string.h>

#include <algorithm>

#include "base/global/CStrId.h"
#include "types.h"

using base::global::CStrId;

struct UnkIdsInlineString_l133e28;
void fn_7100133e28(UnkIdsInlineString_l133e28* self);
void fn_7100133cf0(char* p0, u32 p1);  // reserves room for that many records

namespace {

struct UnkNamedRecord_l1331a8 {
    CStrId id;
    u8 pad_0x8[0x158];
};
static_assert(sizeof(UnkNamedRecord_l1331a8) == 0x160, "record layout");


struct UnkNamedRecordArray_l1331a8 {
    UnkNamedRecord_l1331a8* data;  // 0x0
    u32 count;                     // 0x8

    UnkNamedRecord_l1331a8* begin() { return data; }
    UnkNamedRecord_l1331a8* end() { return &data[count]; }


    // The record named `key`, or the end when there is none.
    UnkNamedRecord_l1331a8* Find(CStrId key) {
        const void* name = key.data;
        return std::find_if(begin(), end(), [name](const UnkNamedRecord_l1331a8& record) {
            return record.id.data == name;
        });
    }

    void Grow(u32 n) {
        fn_7100133cf0(reinterpret_cast<char*>(this), n);
        for (u32 i = count; i < n; ++i) {
            UnkNamedRecord_l1331a8* record = &data[i];
            memset(record, 0, sizeof(*record));
            fn_7100133e28(reinterpret_cast<UnkIdsInlineString_l133e28*>(record));
        }
        count = n;
    }

    // Appends one record and returns it.
    UnkNamedRecord_l1331a8* Add() {
        u32 n = count + 1;
        Grow(n);
        UnkNamedRecord_l1331a8* last = &data[n];
        return n ? &last[-1] : last;
    }
};

}  // namespace

void* fn_71001331a8(void* array, const CStrId* id) {
    UnkNamedRecordArray_l1331a8* self = static_cast<UnkNamedRecordArray_l1331a8*>(array);
    UnkNamedRecord_l1331a8* found = self->Find(*id);
    if (found == self->end())
        found = nullptr;
    if (!found) {
        found = self->Add();
        found->id = *id;
    }
    return found;
}
