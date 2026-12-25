// Unit 48: sets a flag and starts a fade towards 0 (flag set) or 1 over `duration`, or jumps the
// value at once when the duration is not positive.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkFader48 {
    f32 current;   // 0x0
    f32 from;      // 0x4
    f32 to;        // 0x8
    f32 duration;  // 0xc
    f32 elapsed;   // 0x10

    void Start(f32 target, f32 time) {
        from = current;
        to = target;
        duration = time;
        elapsed = 0.0f;
    }
};

struct UnkRumblePlayer_l0702a4 {
    u8 pad_0x0[0x160];
    UnkFader48 fader;  // 0x160
    u8 pad_0x174[0x14];
    f32 jump;      // 0x188
    u8 pad_0x18c[0x17];
    bool dirty;    // 0x1a3
    u8 pad_0x1a4[3];
    bool state;    // 0x1a7
};

void fn_7100070f00(UnkRumblePlayer_l0702a4* self, bool state, f32 duration) {
    if (self->state != state) {
        self->state = state;
        self->dirty = true;
        if (duration <= 0.0f) {
            self->jump = state ? 0.0f : 1.0f;
        } else {
            self->fader.Start(state ? 0.0f : 1.0f, duration);
        }
    }
}
