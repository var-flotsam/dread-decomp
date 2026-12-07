// Unit 2567: true when the object has a current entry with a non-zero weight and its owner's id is neither of two global ids.
// Names and layouts are placeholders.
#include "base/global/CStrId.h"
#include "types.h"

extern base::global::CStrId g_unk_71727c8108;
extern base::global::CStrId g_unk_71727c8110;

struct UnkIdOwner_leb7f08 {
    base::global::CStrId id;
};

struct UnkWeightRecord_leb7f08 {
    u8 pad_0x0[0xd0];
    f32 weight;
    u8 pad_0xd4[4];
};
static_assert(sizeof(UnkWeightRecord_leb7f08) == 0xd8, "layout");

struct UnkWeightedSet_leb7f08 {
    UnkIdOwner_leb7f08* owner;
    u8 pad_0x8[0x44];
    u32 current;
    u8 pad_0x50[0x14];
    UnkWeightRecord_leb7f08 records[1];
};
static_assert(__builtin_offsetof(UnkWeightedSet_leb7f08, records) == 0x64, "layout");

bool fn_7100eb7f08(UnkWeightedSet_leb7f08* self) {
    if (self->owner && self->current != 0xffffffff && self->records[self->current].weight != 0.0f) {
        const base::global::CStrId& id = self->owner->id;
        bool not_first = !(id == g_unk_71727c8108);
        bool not_second = !(id == g_unk_71727c8110);
        return not_first & not_second;
    }
    return false;
}
