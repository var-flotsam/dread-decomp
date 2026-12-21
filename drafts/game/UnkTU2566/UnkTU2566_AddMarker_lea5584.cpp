// Unit 2566 (CMinimapManager::CTunableMinimapManager): adds a record to the owner's keyed table under the next
// free key: a default record is built, moved in, then filled from a position (the record's bounds are a box
// around it), and the owner refreshes. Returns the key. Names and layouts are placeholders.
#include "base/global/CStrId.h"
#include "game/UnkTU2566.h"
#include "types.h"

using base::global::CStrId;

struct UnkRecordArray_leae988;
struct UnkRecord118_leae988;
struct UnkNumberedIds;
struct UnkMinimapOwner;

UnkRecord118_leae988* fn_7100eae988(UnkRecordArray_leae988* self, const u32* key, UnkRecord118_leae988* record);
void fn_7100ea56f0(UnkNumberedIds* self, u32 number);

// A default record on the stack: built by fn_7100e8ba88, destroyed by fn_7100ea7034.
struct UnkTempRecord_lea5584 {
    u64 words[0x118 / 8];

    ~UnkTempRecord_lea5584() { fn_7100ea7034(reinterpret_cast<UnkRecord118*>(this)); }
};
void fn_7100e8ba88(UnkTempRecord_lea5584* self);

struct UnkRecord_lea5584 {
    u32 field_0x0;
    u8 pad_0x4[0x14];
    CStrId id;  // 0x18
    u32 field_0x20;
    f32 field_0x24;
    f32 field_0x28;
    f32 field_0x2c;
    f32 field_0x30;
    f32 field_0x34;
    f32 field_0x38;
};

struct UnkOwner_lea5584 {
    u8 pad_0x0[0xd643f0];
    u8 table[0x28];
    u32 next_key;
};
static_assert(__builtin_offsetof(UnkOwner_lea5584, next_key) == 0xd64418, "layout");

u32 fn_7100ea5584(UnkOwner_lea5584* self, u32 kind, const f32* pos, const CStrId* id, u32 field_0x20) {
    u32 key = self->next_key++;
    UnkRecordArray_leae988* table = reinterpret_cast<UnkRecordArray_leae988*>(self->table);
    UnkRecord_lea5584* record;
    {
        UnkTempRecord_lea5584 temp;
        fn_7100e8ba88(&temp);
        record = reinterpret_cast<UnkRecord_lea5584*>(
            fn_7100eae988(table, &key, reinterpret_cast<UnkRecord118_leae988*>(&temp)));
    }
    record->field_0x0 = kind;
    record->id = *id;
    record->field_0x20 = field_0x20;
    fn_7100ea56f0(reinterpret_cast<UnkNumberedIds*>(record), key);
    record->field_0x24 = pos[0];
    record->field_0x28 = pos[1];
    record->field_0x2c = pos[0] - 100.0f;
    record->field_0x30 = pos[1];
    record->field_0x34 = pos[0] + 100.0f;
    record->field_0x38 = pos[1] + 200.0f;
    fn_7100ea09a0(reinterpret_cast<UnkMinimapOwner*>(self), record, 0);
    fn_7100ea585c(reinterpret_cast<UnkMmOwner_b0199*>(self));
    return key;
}
