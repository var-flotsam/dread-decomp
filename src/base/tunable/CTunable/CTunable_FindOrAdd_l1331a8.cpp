// base::tunable::CTunable's unit: the record named `name` in the array; when there is none, one is added at
// the end (cleared, then constructed by fn_7100133e28) and given the name.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <string.h>

#include "base/global/CStrId.h"
#include "base/tunable/UnkTunableRecords.h"
#include "types.h"

using base::global::CStrId;

struct UnkIdsInlineString_l133e28;
void fn_7100133e28(UnkIdsInlineString_l133e28* self);  // the record's constructor
void fn_7100133cf0(char* p0, u32 p1);                  // reserves room for that many records

static inline void Resize(UnkTunableRecords* self, u32 n) {
    fn_7100133cf0(reinterpret_cast<char*>(self), n);
    for (u32 i = self->count; i < n; ++i) {
        UnkTunableRecord* record = &self->data[i];
        memset(static_cast<void*>(record), 0, sizeof(*record));
        fn_7100133e28(reinterpret_cast<UnkIdsInlineString_l133e28*>(record));
    }
    self->count = n;
}

// Adds a record at the end and returns it.
static inline UnkTunableRecord* Add(UnkTunableRecords* self) {
    u32 n = self->count + 1;
    Resize(self, n);
    UnkTunableRecord* end = &self->data[n];
    return n ? &end[-1] : end;
}

static inline UnkTunableRecord* FindByName(UnkTunableRecords* self, const CStrId& name) {
    UnkTunableRecordIter it = self->Find(name);
    return it == self->end() ? nullptr : it.record;
}

UnkTunableRecord* fn_71001331a8(UnkTunableRecords* self, const CStrId* name) {
    UnkTunableRecord* record = FindByName(self, *name);
    if (!record) {
        record = Add(self);
        record->name = *name;
    }
    return record;
}
