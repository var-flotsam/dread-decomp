// Unit 101 (no reflected class): changes the delay a sound voice still waits before it plays, and plays the voice at
// once when nothing of the delay is left.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/snd/UnkSoundSystemATK.h"
#include "types.h"

using base::snd::UnkSoundSystemATK;

struct UnkSoundVoice_b56;
void fn_71000ff768(UnkSoundSystemATK* self, UnkSoundVoice_b56* voice, f32 time);

// A value on its way from one level to another.
struct UnkFade_l106038 {
    f32 value;
    f32 from;      // 0x4
    f32 to;        // 0x8
    f32 duration;  // 0xc
    f32 elapsed;   // 0x10

    void Start(f32 target, f32 time) {
        duration = time;
        elapsed = 0.0f;
        from = value;
        to = target;
    }
};

struct UnkVoiceState_l106038 {
    UnkFade_l106038 fade;
    u8 pad_0x14[0x78 - 0x14];
    UnkSoundSystemATK* owner;  // 0x78
    u8 pad_0x80[0xec - 0x80];
    f32 volume;  // 0xec
    u8 pad_0xf0[0xfc - 0xf0];
    f32 fade_time;  // 0xfc
    u8 pad_0x100[0x108 - 0x100];
    f32 play_time;  // 0x108
    u8 pad_0x10c[0x110 - 0x10c];
    f32 delay;  // 0x110
    u8 pad_0x114[0x118 - 0x114];
    bool playing;  // 0x118
    u8 pad_0x119[0x11b - 0x119];
    bool stopping;  // 0x11b
    u8 pad_0x11c[0x121 - 0x11c];
    bool muted;   // 0x121
    bool paused;  // 0x122

    void Play() {
        const f32 time = fade_time;
        if (!(delay > 0.0f) && !muted && owner)
            fn_71000ff768(owner, reinterpret_cast<UnkSoundVoice_b56*>(this), time);
        if (time > 0.0f)
            fade.Start(volume, time);
        if (!playing)
            play_time = 0.0f;
        playing = true;
    }
};
static_assert(__builtin_offsetof(UnkVoiceState_l106038, paused) == 0x122, "UnkVoiceState_l106038 layout");

// Whether a voice in this state starts now.
static inline bool StartsNow(bool paused, bool stopping, f32 delay) {
    return !paused && !stopping && delay <= 0.0f;
}

void fn_7100106038(UnkVoiceState_l106038* self, f32 delay) {
    if (self->delay > 0.0f && self->delay != delay) {
        self->delay = delay;
        if (self->playing && StartsNow(self->paused, self->stopping, delay))
            self->Play();
    }
}
