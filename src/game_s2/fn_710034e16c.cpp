// Destructor of an array of records (count at +0x8, each record 0x48 bytes starting at +0xc and
// holding two reference-counted pointers at its start): sets its vtable, releases both pointers of
// every record and empties the array.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkHitRecordList.h"
#include "game/UnkTU437.h"
#include "game_s2/WeakHandle.h"

struct UnkSelf_34e16c;

static inline void Release(UnkRefObject* p) {
    if (p && --p->ref_count == 0)
        p->vf_0x10();
}

void fn_710034e16c(UnkSelf_34e16c* list) {
    UnkHitRecordList* self = reinterpret_cast<UnkHitRecordList*>(list);
    self->vtable = g_unk_7101a23c80 + 2;
    for (u64 i = 0; i < self->field_0x8; i++) {
        Release(self->field_0xc[i].field_0x8);
        Release(self->field_0xc[i].field_0x0);
    }
    self->field_0x8 = 0;
}
