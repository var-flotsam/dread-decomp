// Unless the object at +0x14908 has its flag at +0x50c set, and when the value at +0x1140 is
// positive and the flag at +0x50e is set, stores the value at +0x14804 (-1 when fn_71003ad4dc
// accepts it).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CBossAIComponent.h"
#include "game/UnkSelf_71003ad45c.h"
#include "types.h"

struct UnkSubject {
    u8 pad_0x0[0x50c];
    u8 field_0x50c;
    u8 pad_0x50d;
    u8 field_0x50e;
};

// The base event handler: `event` is passed on by the derived handlers but not read here.
void fn_71003ad45c(UnkSelf_71003ad45c* self, const void* event) {
    if (self->field_0x14908->field_0x50c)
        return;
    s32 value = self->field_0x1140;
    if (value >= 1 && self->field_0x14908->field_0x50e) {
        if (fn_71003ad4dc(self, value, -1.0f))
            self->field_0x14804 = -1;
        else
            self->field_0x14804 = value;
    }
}
