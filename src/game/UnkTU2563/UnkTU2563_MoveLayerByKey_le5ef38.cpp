// The CMinimapData unit (unit 2563): moves a record into the entry a keyed flat map holds under an 8-byte key,
// if there is one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "types.h"

struct UnkLayerRecordA8 {
    base::global::CRntVector<u64> field_0x0;
    u32 field_0x28;
    u8 field_0x2c;
    u8 field_0x2d;
    u8 pad_0x2e[0x12];
    u32 field_0x40;
    u8 pad_0x44[4];
    base::global::CRntVector<u64> field_0x48;
    base::global::CRntVector<u64> field_0x70;
    u32 field_0x98;
    u32 field_0x9c;
    u32 field_0xa0;
    u32 field_0xa4;
};
static_assert(sizeof(UnkLayerRecordA8) == 0xa8, "layout");

struct UnkLayerFlatMapA8 {
    UnkLayerRecordA8* values;
    u64* keys;
    u32 count;

    UnkLayerRecordA8* End() { return &values[count]; }
    UnkLayerRecordA8* Find(const u64* key) {
        for (u64 i = 0; i < count; ++i)
            if (keys[i] == *key)
                return values + i;
        return values + count;
    }
};

void fn_7100e5ef38(UnkLayerFlatMapA8* self, const u64* key, UnkLayerRecordA8* value) {
    UnkLayerRecordA8* dst = self->Find(key);
    if (dst == self->End())
        return;
    dst->field_0x28 = value->field_0x28;
    dst->field_0x2c = value->field_0x2c;
    dst->field_0x2d = 1;
    dst->field_0x0 = static_cast<base::global::CRntVector<u64>&&>(value->field_0x0);
    dst->field_0x40 = value->field_0x40;
    dst->field_0x48 = static_cast<base::global::CRntVector<u64>&&>(value->field_0x48);
    dst->field_0x70 = static_cast<base::global::CRntVector<u64>&&>(value->field_0x70);
    dst->field_0x98 = value->field_0x98;
    dst->field_0x9c = value->field_0x9c;
    dst->field_0xa0 = value->field_0xa0;
    dst->field_0xa4 = value->field_0xa4;
}
