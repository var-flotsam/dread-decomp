// base::tunable::CTunable's unit: erases the record an iterator names (UnkTunableRecords): the record is
// destroyed and each later one moved down one. Returns the slot the iterator named.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/UnkTunableLine.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/tunable/CTunable.h"
#include "base/tunable/UnkTunableRecords.h"
#include "types.h"

using base::global::CStrId;

// The record with its destructor (fn_7100133be4) and its move.
struct UnkMovedRecord_l133568 {
    CStrId name;
    CStrId field_0x8;
    CStrId field_0x10;
    UnkTunableLine line;  // 0x18

    // Moves `other`'s contents into this uninitialised record.
    void MoveFrom(UnkMovedRecord_l133568& other) {
        CStrId::MoveConstruct(&name, other.name);
        CStrId::MoveConstruct(&field_0x8, other.field_0x8);
        CStrId::MoveConstruct(&field_0x10, other.field_0x10);
        new (&line) UnkTunableLine();
        line = other.line;
    }
    void Destroy() { fn_7100133be4(reinterpret_cast<UnkIdsString_133be4*>(this)); }
};
static_assert(sizeof(UnkMovedRecord_l133568) == sizeof(UnkTunableRecord), "layout");

static inline void EraseAt(base::global::CRntVector<UnkMovedRecord_l133568>* self, u32 index) {
    if (index >= self->count)
        return;
    self->data[index].Destroy();
    for (u64 i = index; i < self->count - 1; ++i) {
        UnkMovedRecord_l133568* record = &self->data[i];
        record->MoveFrom(record[1]);
        (&self->data[i] + 1)->Destroy();
    }
    self->count = self->count - 1;
}

UnkTunableRecordIter fn_7100133568(UnkTunableRecords* self, UnkTunableRecordIter it) {
    u32 index = it.record - self->data;
    EraseAt(reinterpret_cast<base::global::CRntVector<UnkMovedRecord_l133568>*>(self), index);
    return {&self->data[index]};
}
