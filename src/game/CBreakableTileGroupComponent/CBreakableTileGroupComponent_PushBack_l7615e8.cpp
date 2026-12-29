// CBreakableTileGroupComponent unit: appends a record (moved in) to the array of 0x48-byte records, growing
// its capacity by the step when full.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CRntVector.h"
#include "game/CBreakableTileGroupComponent.h"
#include "game/UnkTileInfo_l7615e8.h"
#include "game/UnkTileRecordElem_b43a2.h"
#include "types.h"

void fn_71007615e8(base::global::CRntVector<UnkTileRecordElem_b43a2>* array, UnkTileInfo_l7615e8* record) {
    auto* self = reinterpret_cast<base::global::CRntVector<UnkTileInfo_l7615e8>*>(array);
    u32 n = self->count;
    u32 capacity = self->capacity;
    if (capacity <= n && self->step != 0)
        capacity = self->GrownCapacity(n);
    if ((s32)n >= (s32)capacity)
        for (;;) {
        }
    fn_71007613d8(array, capacity);
    new (&self->data[self->count]) UnkTileInfo_l7615e8(static_cast<UnkTileInfo_l7615e8&&>(*record));
    ++self->count;
}
