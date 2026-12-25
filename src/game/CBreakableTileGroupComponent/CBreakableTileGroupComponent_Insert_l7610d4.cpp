// CBreakableTileGroupComponent unit: moves a record in at an index of the array of 0x48-byte records,
// moving the later records up one place; at the end it appends (fn_71007615e8).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/CBreakableTileGroupComponent.h"
#include "game/UnkTileEntry_bt.h"
#include "game/UnkTileRecordElem_b43a2.h"
#include "types.h"

using base::global::CStrId;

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

void fn_71007615e8(base::global::CRntVector<UnkTileRecordElem_b43a2>* array, UnkTileRecordPush_l7615e8* record);

// An entry of a record's array; destroyed through its vtable.
struct UnkTileEntry_l758e8c {
    virtual ~UnkTileEntry_l758e8c();
    u8 pad_0x8[0x38];
};

// The record's entries, freed with the record.
struct UnkTileEntries_l758e8c {
    base::global::CRntVector<UnkTileEntry_l758e8c> entries;

    UnkTileEntries_l758e8c(UnkTileEntries_l758e8c&&) = default;
    ~UnkTileEntries_l758e8c() { entries.Free(); }
};

struct UnkTileRecord_l758e8c {
    u64 field_0x0;
    u32 field_0x8;
    CStrId id;                       // 0x10
    UnkTileEntries_l758e8c entries;  // 0x18
    bool field_0x40;

    UnkTileRecord_l758e8c(UnkTileRecord_l758e8c&& other)
        : field_0x0(other.field_0x0), field_0x8(other.field_0x8), id(other.id),
          entries(static_cast<UnkTileEntries_l758e8c&&>(other.entries)), field_0x40(other.field_0x40) {}
};
static_assert(sizeof(UnkTileRecord_l758e8c) == 0x48, "UnkTileRecord_l758e8c layout");

void fn_71007610d4(base::global::CRntVector<UnkTileRecordElem_b43a2>* array, UnkTileRecordPush_l7615e8* value,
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
    auto* records = reinterpret_cast<base::global::CRntVector<UnkTileRecord_l758e8c>*>(array);
    for (u32 i = records->count - 1; i >= index;) {
        UnkTileRecord_l758e8c* e = &records->data[i];
        new (&e[1]) UnkTileRecord_l758e8c(static_cast<UnkTileRecord_l758e8c&&>(*e));
        records->data[i].~UnkTileRecord_l758e8c();
        if (i-- == 0)
            break;
    }
    auto* slots = reinterpret_cast<UnkTileRecordPush_l7615e8*>(array->data);
    new (&slots[index]) UnkTileRecordPush_l7615e8(static_cast<UnkTileRecordPush_l7615e8&&>(*value));
    ++array->count;
}
