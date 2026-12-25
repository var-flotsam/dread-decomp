// Unit 285: stores a new alpha and applies it (clamped at zero) to the colour of every entry of the
// owner's list, reading each colour (fn_71001934e0) and setting it back as a vector (fn_7100193410).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/color/CColor4F.h"
#include "game/UnkTU211.h"
#include "types.h"

using base::color::CColor4F;

struct UnkEntryListA1_134 {
    u8 pad_0x0[0x24];
    u32 count;  // 0x24
};

struct UnkHolder_l2087c0 {
    u8 pad_0x0[0x78];
    UnkEntryListA1_134* list;  // 0x78
};

struct UnkAlphaOwner_l2087c0 {
    u8 pad_0x0[0x108];
    UnkHolder_l2087c0* holder;  // 0x108
    u8 pad_0x110[0x8];
    f32 alpha;  // 0x118
};

static inline void SetColor(UnkEntryListA1_134* list, u32 index, const CColor4F* color) {
    fn_7100193410(list, index, 0, fn_7100030878(color), 1);
}

void fn_71002087c0(UnkAlphaOwner_l2087c0* self, f32 alpha) {
    self->alpha = alpha;
    UnkEntryListA1_134* list = self->holder->list;
    u32 count = list->count;
    CColor4F color(1.0f, 1.0f, 1.0f, 1.0f);
    if (count == 0)
        return;
    f32 a = alpha <= 0.0f ? 0.0f : alpha;
    for (u32 i = 0;; ++i) {
        fn_71001934e0(list, i, 0, &color, 1);
        color.a = a;
        SetColor(self->holder->list, i, &color);
        if (count - 1 == i)
            break;
        list = self->holder->list;
    }
}
