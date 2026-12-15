// Unit 281 (base::reflection): stores a 24-byte value into a list owner, then for every entry with a
// zero vector and a target sets the target's ratio (numerator / denominator of the value).
// Names and layouts are placeholders.
#include "types.h"

struct UnkRatioInner_l20296c {
    u8 pad_0x0[0x94];
    f32 ratio;  // 0x94
};

struct UnkRatioTarget_l20296c {
    u8 pad_0x0[0x108];
    UnkRatioInner_l20296c* inner;  // 0x108
};

struct UnkRatioEntry_l20296c {
    UnkRatioTarget_l20296c* target;  // 0x0
    u32 v0, v1, v2, v3;              // 0x8
    u8 pad_0x18[0x10];
};

struct UnkRatioValue_l20296c {
    u64 field_0x0;
    u32 numerator;    // 0x8
    u32 denominator;  // 0xc
    u64 field_0x10;
};

struct UnkRatioList_l20296c {
    u8 pad_0x0[8];
    UnkRatioEntry_l20296c* entries;  // 0x8
    u32 count;                       // 0x10
    u8 pad_0x14[0x1c];
    UnkRatioValue_l20296c value;  // 0x30
};

// NON_MATCHING(minor): the value's first word is stored before the entry count is read, after it in
// the original, and the loop's cursor and remaining length swap registers (order and registers only).
void fn_710020296c(UnkRatioList_l20296c* self, const UnkRatioValue_l20296c* value) {
    self->value = *value;
    UnkRatioEntry_l20296c* e = self->entries;
    UnkRatioEntry_l20296c* end = e + self->count;
    for (; e != end; ++e) {
        if (e->v2 == 0 && e->v3 == 0 && e->v0 == 0 && e->v1 == 0 && e->target && value->denominator)
            e->target->inner->ratio = (f32)value->numerator / (f32)value->denominator;
    }
}
