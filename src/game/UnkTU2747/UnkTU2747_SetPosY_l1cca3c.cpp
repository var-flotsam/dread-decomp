// GUI::CDisplayObject y setter, mode 0 (unit 2747): stores y and marks the object changed.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "base/math/UnkScaleTolerance.h"
#include "game/UnkGuiDisplayObject.h"
#include "types.h"

struct UnkGuiPlacementY {
    u8 pad_0x0[0x78];
    u32 h_mode;  // 0x78
    u32 v_mode;  // 0x7c
    base::math::CVector2D position;  // 0x80
    u8 pad_0x88[0xc];
    f32 scale_x;  // 0x94
    f32 scale_y;  // 0x98
};

void fn_71011cca3c(UnkGuiDisplayObject* self, f32 y) {
    UnkGuiPlacementY* p = reinterpret_cast<UnkGuiPlacementY*>(self);
    if (p->v_mode == 0 && p->position.x - p->position.x == 0.0f && y - p->position.y == 0.0f)
        return;
    p->position.y = y;
    f32 sx = p->scale_x;
    p->v_mode = 0;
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
