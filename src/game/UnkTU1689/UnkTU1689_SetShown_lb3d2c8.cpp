// GUI::CMapMenuController's unit (1689): sets the id the menu shows, then either refreshes the
// menu or, when the id changed or nothing valid was shown, resets a text block.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "game/UnkTU2567.h"
#include "types.h"

using base::global::CStrId;

struct UnkMapMenu_lb3d2c8 {
    u8 pad_0x0[0x3c0];
    u8 field_0x3c0[0xd8];
    CStrId field_0x498;
    CStrId field_0x4a0;
};

void fn_7100b40f2c(UnkMapMenu_lb3d2c8* self, bool instant, f32 delay);

static inline bool IsEmptyId(const CStrId& id) {
    return id.data == &g_string_pool->empty;
}

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_7100b3d2c8(UnkMapMenu_lb3d2c8* self, const CStrId* id, bool refresh) {
    if (refresh) {
        self->field_0x4a0 = *id;
        fn_7100b40f2c(self, true, 0.0f);
        return;
    }
    if (self->field_0x498 == *id) {
        if (self->field_0x4a0 == self->field_0x498)
            return;
        if (IsEmptyId(self->field_0x4a0))
            return;
    }
    self->field_0x4a0 = *id;
    fn_7100eb7358(self->field_0x3c0, 0, 0);
}
