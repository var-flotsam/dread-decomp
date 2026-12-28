// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"
#include "base/core/AssetName.h"
#include "base/global/CStrId.h"
#include "game/UnkTU2564.h"
#include "base/UnkCloneCalls.h"
#include "base/UnkPooledStrId.h"

// As its definition (src/game_aca57c/fn_7100e4ee60.cpp) has it.
template <class Value>
struct UnkIdRecordTable;
struct UnkIdRecord18;

using UnkIdWords4Array_le71b88 = base::global::CRntSmallDictionary<base::global::CStrId, UnkIdWords4>;

// A value of the array: an id and four words.
struct Unk1_7100e71b88 {
    base::global::StringPoolEntry* field_0x0;  // 0x0
    u32 field_0x8[4];                        // 0x8
};

// Parallel arrays of values and id keys.
struct Unk0_7100e71b88 {
    Unk1_7100e71b88* field_0x0;           // 0x0
    base::global::StringPoolEntry** field_0x8;  // 0x8
    u32 field_0x10;                           // 0x10
    u32 field_0x14;                           // 0x14
};

// Copy assignment: clears, reallocates when the capacity differs, then copies values and keys.
// NON_MATCHING(functional): Operations differ from the original; behaves the same on every input tools/equiv_test.py --any-kind tried, with full coverage. Owes a match.
Unk0_7100e71b88* fn_7100e71b88(Unk0_7100e71b88* self, const Unk0_7100e71b88* other) {
    if (self != other) {
        fn_7100e71cc4(reinterpret_cast<UnkIdRecordTable<UnkIdRecord18>*>(self));
        if (other->field_0x10 != self->field_0x14) {
            UnkIdWords4Array_le71b88* array = reinterpret_cast<UnkIdWords4Array_le71b88*>(self);
            fn_7100e71e04(array);
            fn_7100e71984(array, other->field_0x10);
        }
        self->field_0x10 = other->field_0x10;
        for (u64 i = 0; i < self->field_0x10; ++i) {
            Unk1_7100e71b88* dst = &self->field_0x0[i];
            const Unk1_7100e71b88* src = &other->field_0x0[i];
            dst->field_0x0 = src->field_0x0;
            if (&g_string_pool->empty != dst->field_0x0)
                ++dst->field_0x0->ref_count;
            for (u32 j = 0; j < 4; ++j)
                dst->field_0x8[j] = src->field_0x8[j];
        }
        self->field_0x10 = other->field_0x10;
        for (u64 i = 0; i < self->field_0x10; ++i) {
            base::global::StringPoolEntry* d = other->field_0x8[i];
            self->field_0x8[i] = d;
            if (&g_string_pool->empty != d)
                ++d->ref_count;
        }
    }
    return self;
}
