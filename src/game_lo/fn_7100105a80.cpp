// Stops a sound: tells the callback object and drops it, then, when the sound is started, marks it stopped.
// One still waiting for its start never starts; any other fades out over `fade` seconds (the stored time
// when negative), at once or after `delay` seconds (at most 10).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/snd/UnkSound.h"
#include "types.h"

void fn_71000ff8c4(void* p, UnkSound* owner, f32 fade);

void fn_7100105a80(UnkSound* self, f32 fade, f32 delay) {
    if (self->field_0x80) {
        self->field_0x80->vf_0(self);
        self->field_0x80 = nullptr;
    }
    if (!self->field_0x118)
        return;
    self->field_0x122 = true;
    self->field_0x118 = false;
    if (self->field_0x110 > 0.0f) {
        self->field_0x110 = -1.0f;
        self->field_0x121 = true;
        return;
    }
    if (fade < 0.0f)
        fade = self->field_0x100;
    if (delay <= 0.0f) {
        self->field_0x104 = 0.0f;
        fn_71000ff8c4(self->field_0x78, self, fade);
    } else if (delay >= 10.0f) {
        self->field_0x104 = 10.0f;
    } else {
        self->field_0x104 = delay;
    }
    f32 remaining = self->field_0x104;
    self->field_0x100 = fade;
    if (fade > 0.0f && remaining <= 0.0f) {
        self->field_0x4 = self->field_0x0;
        self->field_0x8 = 0;
        self->field_0xc = fade;
        self->field_0x10 = 0;
    }
}
