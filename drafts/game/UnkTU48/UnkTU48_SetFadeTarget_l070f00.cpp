// Unit 48: sets a flag and starts a fade towards 0 (flag set) or 1 over `duration`, or jumps the
// value at once when the duration is not positive. Names and layouts are placeholders.
#include "types.h"

struct UnkFadeHolder48 {
    u8 pad_0x0[0x160];
    f32 current;   // 0x160
    f32 from;      // 0x164
    f32 to;        // 0x168
    f32 duration;  // 0x16c
    f32 elapsed;   // 0x170
    u8 pad_0x174[0x13];
    f32 jump;      // 0x188
    u8 pad_0x18c[0x17];
    bool dirty;    // 0x1a3
    u8 pad_0x1a4[3];
    bool state;    // 0x1a7
};

void fn_7100070f00(UnkFadeHolder48* self, bool state, f32 duration) {
    if (self->state != state) {
        self->state = state;
        self->dirty = true;
        if (!(duration <= 0.0f)) {
            self->from = self->current;
            self->to = state ? 0.0f : 1.0f;
            self->duration = duration;
            self->elapsed = 0.0f;
        } else {
            self->jump = state ? 0.0f : 1.0f;
        }
    }
}
