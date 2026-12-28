// base::tunable::CTunable's unit: erases one 0x160-byte record of an array (three string ids and a
// string with inline storage): the record is destroyed and each later one moved down one. Returns the
// slot the iterator named.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/UnkTunableLine.h"
#include "base/global/CStrId.h"
#include "base/tunable/CTunable.h"
#include "types.h"

using base::global::CStrId;

struct UnkTunableRecord_l133568 {
    CStrId id_a;          // 0x0
    CStrId id_b;          // 0x8
    CStrId id_c;          // 0x10
    UnkTunableLine line;  // 0x18

    void Destroy() { fn_7100133be4(reinterpret_cast<UnkIdsString_133be4*>(this)); }
    // Moves `other`'s contents into this uninitialised record.
    void MoveFrom(UnkTunableRecord_l133568& other) {
        CStrId::MoveConstruct(&id_a, other.id_a);
        CStrId::MoveConstruct(&id_b, other.id_b);
        CStrId::MoveConstruct(&id_c, other.id_c);
        new (&line) UnkTunableLine();
        line = other.line;
    }
};
static_assert(sizeof(UnkTunableRecord_l133568) == 0x160, "record layout");

struct UnkTunableRecords_l133568 {
    UnkTunableRecord_l133568* data;  // 0x0
    u32 count;                       // 0x8
};

UnkTunableRecord_l133568* fn_7100133568(UnkTunableRecords_l133568* self, UnkTunableRecord_l133568* it) {
    s64 diff = it - self->data;
    u32 index = diff;
    if (static_cast<u32>(diff) < self->count) {
        self->data[index].Destroy();
        u32 last = self->count - 1;
        if (index < last) {
            u64 i = index;
            do {
                self->data[i].MoveFrom(self->data[i + 1]);
                self->data[i + 1].Destroy();
                ++i;
                last = self->count - 1;
            } while (i < last);
        }
        self->count = last;
    }
    return &self->data[index];
}
