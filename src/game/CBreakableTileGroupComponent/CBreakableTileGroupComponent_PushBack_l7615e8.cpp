// CBreakableTileGroupComponent unit: appends a record (moved in) to the array of 0x48-byte records, growing
// its capacity by the step when full.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/CBreakableTileGroupComponent.h"
#include "game/UnkTileEntry_bt.h"
#include "game/UnkTileRecordElem_b43a2.h"
#include "types.h"

struct UnkTileRecordPush_l7615e8 {
    u32 field_0x0;
    u32 field_0x4;
    u32 field_0x8;
    base::global::CStrId field_0x10;
    base::global::CRntVector<UnkTileEntry_bt> field_0x18;
    u8 field_0x40;

    UnkTileRecordPush_l7615e8(UnkTileRecordPush_l7615e8&& other)
        : field_0x0(other.field_0x0), field_0x4(other.field_0x4), field_0x8(other.field_0x8),
          field_0x10(other.field_0x10),
          field_0x18(static_cast<base::global::CRntVector<UnkTileEntry_bt>&&>(other.field_0x18)),
          field_0x40(other.field_0x40) {}
};
static_assert(sizeof(UnkTileRecordPush_l7615e8) == 0x48, "record layout");

void fn_71007615e8(base::global::CRntVector<UnkTileRecordElem_b43a2>* array, UnkTileRecordPush_l7615e8* record) {
    auto* self = reinterpret_cast<base::global::CRntVector<UnkTileRecordPush_l7615e8>*>(array);
    u32 n = self->count;
    u32 capacity = self->capacity;
    if (capacity <= n && self->step != 0)
        capacity = self->GrownCapacity(n);
    if ((s32)n >= (s32)capacity)
        for (;;) {
        }
    fn_71007613d8(array, capacity);
    new (&self->data[self->count]) UnkTileRecordPush_l7615e8(static_cast<UnkTileRecordPush_l7615e8&&>(*record));
    ++self->count;
}
