// GUI::CDisplayObject x setter, mode 0 (unit 2747): stores x and marks the object changed.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/UnkScaleTolerance.h"
#include "game/UnkGuiDisplayObject.h"
#include "game/UnkGuiItemState.h"
#include "types.h"

void fn_71011cc65c(f32 x, UnkGuiDisplayObject* self) {
    UnkGuiItemState* p = &self->field_0x78;
    if (p->anchor.horizontal == 0 && p->anchor.offset.y - p->anchor.offset.y == 0.0f && x - p->anchor.offset.x == 0.0f)
        return;
    p->anchor.offset.x = x;
    f32 sx = p->scale_x;
    p->anchor.horizontal = 0;
    f32 eps = g_unk_7101647774;
    u32 bits;
    if (!(sx - eps > 1.0f || sx + eps < 1.0f || p->scale_y - eps > 1.0f || eps + p->scale_y < 1.0f)) {
        bits = 1;
        if (!self->field_0x184) {
            self->field_0x184 = true;
            self->vf_0xa0();
        }
    } else {
        if (!self->field_0x184) {
            self->field_0x184 = true;
            self->vf_0xa0();
        }
        bits = 0x11;
    }
    self->field_0x183 = true;
    self->field_0x144 |= bits;
}
