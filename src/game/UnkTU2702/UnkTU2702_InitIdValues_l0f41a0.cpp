// UnkTU2702 (CAIComponent unit): builds a table of ten (string id, value) pairs, all ids empty, then copies
// the given pairs into it in order (a longer list is ignored).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CStrId.h"
#include "game/UnkTU2702.h"
#include "types.h"

using base::global::CStrId;

void fn_71010f41a0(UnkIdValueTable_l0f41a0* self, UnkIdValueList_l0f41a0 items) {
    for (UnkIdValue_l0f41a0& entry : self->entries)
        new (&entry.id) CStrId();
    if (static_cast<u64>(static_cast<u32>(items.size())) <= 10) {
        u32 i = 0;
        for (UnkIdValue_l0f41a0 item : items)
            self->entries[i++] = item;
    }
}
