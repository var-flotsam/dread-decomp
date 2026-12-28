// Unit 1581 (CAccessPointComponent): samples the component's lut (20 samples a second) at the dialogue voice's time,
// raises the dialogue manager's fade value while it plays, and sets the voice's and the loop's volumes.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkCloneHelpers.h"
#include "game/CAccessPointCommanderComponent.h"
#include "game/CAccessPointComponent.h"
#include "game/UnkSoundHandle_ovb0126.h"
#include "game/UnkTU101.h"
#include "game/UnkTU2615.h"
#include "types.h"

struct UnkAccessPointPair_A6_b62;
struct UnkAccessPoint_la721e0;
struct UnkSoundHandleHolder_b47a3;

// Samples of a level over time.
struct UnkFloatTable {
    f32* values;
    u32 count;
};

f32 fn_7100065f50(UnkFloatTable* table, f32 t, bool interpolate);
bool fn_7100a721e0(UnkAccessPoint_la721e0* self);
bool fn_7100fb9490(void* manager);
f32 fn_7100fb94d4(UnkSoundHandleHolder_b47a3* self);
void fn_7100fb9518(void* manager, f32 value);
f32 fn_7100fb953c(void* manager);

// The component's tunable (CTunableAccessPointComponent).
struct UnkApTunable_la6fe44 {
    u8 pad_0x0[0x24];
    f32 loop_gain_max;  // 0x24
    u8 pad_0x28[0xc];
    f32 voice_gain_max;  // 0x34
    f32 voice_fade_in_time;
    f32 voice_fade_out_time;  // 0x3c
};

struct UnkAp_la6fe44 {
    u8 pad_0x0[0x8e8];
    UnkSoundHandle_ovb0126 loop;   // 0x8e8
    UnkSoundHandle_ovb0126 voice;  // 0x8f8
    u8 pad_0x908[0x96c - 0x908];
    f32 level;          // 0x96c
    f32 time;           // 0x970
    f32 duration;       // 0x974
    UnkFloatTable lut;  // 0x978
};
static_assert(__builtin_offsetof(UnkAp_la6fe44, level) == 0x96c, "layout");
static_assert(__builtin_offsetof(UnkAp_la6fe44, lut) == 0x978, "layout");

// The part of a playing sound read here.
struct UnkVoice_la6fe44 {
    u8 pad_0x0[0x11a];
    bool paused;  // 0x11a
};

// The manager that plays the dialogue.
static inline void* DialogManager() {
    void* manager = g_unk_717274ea80;
    if (!manager) {
        manager = AllocateObject(0xa0, 0x3f);
        fn_7100fb790c(manager);
        g_unk_717274ea80 = manager;
    }
    return manager;
}

static inline const UnkApTunable_la6fe44& Tunable() {
    return reinterpret_cast<const UnkApTunable_la6fe44&>(g_tunable_access_point_component);
}

// How far the dialogue's voice has played.
static inline f32 VoiceTime(void* manager) {
    return fn_7100fb94d4(static_cast<UnkSoundHandleHolder_b47a3*>(manager));
}

// Raises the dialogue manager's fade value to `value`, never lowering it.
static inline void RaiseFade(void* manager, f32 value) {
    if (fn_7100fb953c(manager) < value)
        fn_7100fb9518(DialogManager(), value);
}

void fn_7100a6fe44(UnkAccessPointPair_A6_b62* pair) {
    UnkAp_la6fe44* self = reinterpret_cast<UnkAp_la6fe44*>(pair);
    f32 level = 0.0f;
    if (fn_7100a721e0(reinterpret_cast<UnkAccessPoint_la721e0*>(pair))) {
        f32 step = 20.0f / static_cast<f32>(self->lut.count);
        self->duration = 1.0f / step;
        bool playing = fn_7100fb9490(DialogManager());
        void* manager = DialogManager();
        if (playing) {
            self->time = VoiceTime(manager);
            if (self->time > 0.0f) {
                level = fn_7100065f50(&self->lut, step * self->time, true);
                f32 fade = self->time / self->duration * 2.0f;
                RaiseFade(DialogManager(), fade);
            }
        } else {
            RaiseFade(manager, 1.0f);
        }
    }
    self->level = level;

    if (self->voice.Playing()) {
        f32 volume = level * level * Tunable().voice_gain_max;
        if (volume <= 0.001f) {
            fn_7100105c9c(reinterpret_cast<UnkPlayingSound_ovb0074*>(self->voice.Get()), Tunable().voice_fade_out_time);
        } else {
            if (reinterpret_cast<UnkVoice_la6fe44*>(self->voice.Get())->paused)
                fn_7100105cf0(reinterpret_cast<UnkPlayingSound_ovb0074*>(self->voice.Get()), 0.2f);
            fn_7100105d34(self->voice.Get(), __builtin_fmaxf(volume, 0.001f), false, Tunable().voice_fade_out_time);
        }
    }
    if (self->loop.Playing())
        fn_7100105d34(self->loop.Get(), Tunable().loop_gain_max, false, 0.2f);
}
