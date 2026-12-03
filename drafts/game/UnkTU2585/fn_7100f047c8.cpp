// UnkTU2585: computes a fade-in scale from elapsed time and stores it, then continues to the update.
// Names and layouts are placeholders.
#include "types.h"

void fn_7100f04e7c(char* p0, f32 f0);

struct UnkFadeRange {
    u8 pad_0x00[0x10];
    f32 field_0x10;
    f32 field_0x14;
};

struct UnkFade {
    u8 pad_0x00[8];
    UnkFadeRange* field_0x8;
    u8 pad_0x10[0xc];
    f32 field_0x1c;
    f32 field_0x20;
    u8 field_0x24;
};

void fn_7100f047c8(UnkFade* self, f32 dt) {
    if (!self->field_0x24) {
        UnkFadeRange* range = self->field_0x8;
        f32 base = range->field_0x10;
        f32 end = range->field_0x14;
        f32 t = (end - self->field_0x20) / 0.2f;
        f32 c = !(t >= 1.0f) ? t : 1.0f;
        f32 ramp = c * 0.75f + 0.25f;
        f32 scale = !(t <= 0.0f) ? ramp : 0.25f;
        self->field_0x1c = base * scale;
    }
    fn_7100f04e7c((char*)self, dt);
}
