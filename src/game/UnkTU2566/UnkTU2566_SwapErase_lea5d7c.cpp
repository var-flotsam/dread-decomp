// Unit 2566 (CMinimapManager::CTunableMinimapManager): erases a record from the keyed array of 0x118-byte records
// by u32 key: the record is destroyed (fn_7100ea7034) and the last one, with its key, moved into its place; returns
// the record now at that place.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/UnkTwoStepStrId.h"
#include "game/UnkKeyed118Value.h"
#include "game/UnkTU2566.h"
#include "types.h"

struct UnkPair_lea5d7c {
    f32 field_0x0[2];
};

struct UnkRecord118_lea5d7c {
    UnkPair_lea5d7c field_0x0;
    UnkMovedStrId field_0x8;
    UnkMovedStrId field_0x10;
    UnkMovedStrId field_0x18;
    u32 field_0x20;
    u32 field_0x24;
    u32 field_0x28;
    u32 field_0x2c;
    u32 field_0x30;
    u32 field_0x34;
    u32 field_0x38;
    u32 unk_0x3c;
    UnkKeyed118Value_0x40 field_0x40;

    UnkRecord118_lea5d7c(UnkRecord118_lea5d7c&& other)
        : field_0x0(other.field_0x0), field_0x8(static_cast<UnkMovedStrId&&>(other.field_0x8)),
          field_0x10(static_cast<UnkMovedStrId&&>(other.field_0x10)),
          field_0x18(static_cast<UnkMovedStrId&&>(other.field_0x18)), field_0x20(other.field_0x20),
          field_0x24(other.field_0x24), field_0x28(other.field_0x28), field_0x2c(other.field_0x2c),
          field_0x30(other.field_0x30), field_0x34(other.field_0x34), field_0x38(other.field_0x38),
          field_0x40(static_cast<UnkKeyed118Value_0x40&&>(other.field_0x40)) {}
};
static_assert(sizeof(UnkRecord118_lea5d7c) == 0x118, "UnkRecord118_lea5d7c layout");

static inline void Destroy(UnkRecord118_lea5d7c* record) { fn_7100ea7034(reinterpret_cast<UnkRecord118*>(record)); }

struct UnkRecordArray_lea5d7c {
    UnkRecord118_lea5d7c* values;
    u32* keys;
    u32 count;
    u32 capacity;
};

void* fn_7100ea5d7c(char* self, void* record) {
    auto* array = reinterpret_cast<UnkRecordArray_lea5d7c*>(self);
    s64 index = static_cast<UnkRecord118_lea5d7c*>(record) - array->values;
    Destroy(&array->values[static_cast<u32>(index)]);
    u32 last = array->count - 1;
    if (last != static_cast<u32>(index)) {
        new (&array->values[static_cast<u32>(index)])
            UnkRecord118_lea5d7c(static_cast<UnkRecord118_lea5d7c&&>(array->values[last]));
        Destroy(&array->values[array->count - 1]);
        array->keys[static_cast<u32>(index)] = array->keys[array->count - 1];
    }
    --array->count;
    return &array->values[static_cast<u32>(index)];
}
