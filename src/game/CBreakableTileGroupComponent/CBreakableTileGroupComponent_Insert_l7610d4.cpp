// CBreakableTileGroupComponent unit: moves a record in at an index of the array of 0x48-byte records,
// moving the later records up one place; at the end it appends (fn_71007615e8).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CRntVector.h"
#include "game/CBreakableTileGroupComponent.h"
#include "game/UnkElement_7100758e8c.h"
#include "game/UnkTileInfo_l7615e8.h"
#include "game/UnkTileRecordElem_b43a2.h"
#include "types.h"

void fn_71007615e8(base::global::CRntVector<UnkTileRecordElem_b43a2>* array, UnkTileInfo_l7615e8* record);

void fn_71007610d4(base::global::CRntVector<UnkTileRecordElem_b43a2>* array, UnkTileInfo_l7615e8* value,
                   u32 index) {
    if (index == array->count) {
        fn_71007615e8(array, value);
        return;
    }
    u32 n = array->count;
    u32 capacity = array->capacity;
    if (capacity <= n && array->step != 0)
        capacity = (n / array->step + 1) * array->step;
    fn_71007613d8(array, capacity);
    auto* records = reinterpret_cast<base::global::CRntVector<UnkElement_7100758e8c>*>(array);
    for (u32 i = records->count - 1; i >= index;) {
        UnkElement_7100758e8c* e = &records->data[i];
        new (&e[1]) UnkElement_7100758e8c(static_cast<UnkElement_7100758e8c&&>(*e));
        records->data[i].~UnkElement_7100758e8c();
        if (i-- == 0)
            break;
    }
    auto* slots = reinterpret_cast<UnkTileInfo_l7615e8*>(array->data);
    new (&slots[index]) UnkTileInfo_l7615e8(static_cast<UnkTileInfo_l7615e8&&>(*value));
    ++array->count;
}
