// Unit 291: sets a scene item's (engine/scene/UnkToggle.h) enabled flag at 0xf9; when it changes, the
// listener hears both effective flags, and with 0xf6 set the value is copied into the object at +0x108
// (at +0x358 and +0x70).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "engine/scene/UnkToggle.h"
#include "types.h"

// As fn_71001f3224 does: a change of 0xf9 is reported to the listener with both effective flags.
static inline void SetEnabled(UnkToggle* self, bool on) {
    if (on != self->flag_0xf9) {
        self->flag_0xf9 = on;
        if (self->listener_0x8) {
            fn_71001eef58(self->listener_0x8, self, on && self->flag_0xf8);
            fn_71001eef74(self->listener_0x8, self, self->flag_0xf9 && self->flag_0xf6);
        }
    }
}

struct UnkToggleTarget_710020db44 {
    u8 pad_0x0[0x70];
    u8 field_0x70;
    u8 pad_0x71[0x2e7];
    u8 field_0x358;
};

// NON_MATCHING(functional): Control flow differ from the original; behaves the same on every input tools/equiv_test.py --any-kind tried, with full coverage. Owes a match.
void fn_710020db44(char* item, bool on) {
    UnkToggle* self = reinterpret_cast<UnkToggle*>(item);
    SetEnabled(self, on);
    if (self->flag_0xf6) {
        auto* target = reinterpret_cast<UnkToggleTarget_710020db44*>(self->src_0x108);
        target->field_0x358 = target->field_0x70 = on;
    }
}
