// nn::atk unit 2772: brings an emitter's voices up to date: starts them when asked to, applies a pending
// pause, then updates each voice and switches its state.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkTU2772.h"
#include "game/UnkTU99.h"
#include "types.h"

// What a voice sends to the outputs.
struct UnkAtkOutputMix_l22d3bc {
    f32 values[24];
};
static_assert(sizeof(UnkAtkOutputMix_l22d3bc) == 0x60, "UnkAtkOutputMix_l22d3bc layout");

// The intermediate volumes the mix is worked out from.
struct UnkAtkMixVolume_l22d3bc {
    u8 unk_0x0[0x60];
};

struct UnkAtkEmitterVoice_l22d3bc {
    u8 pad_0x0[0x8];
    f32 pitch;                    // 0x8
    f32 volume;                   // 0xc
    UnkAtkOutputMix_l22d3bc mix;  // 0x10
    u8 pad_0x70[0x70];
};
static_assert(sizeof(UnkAtkEmitterVoice_l22d3bc) == 0xe0, "UnkAtkEmitterVoice_l22d3bc layout");

struct UnkAtkMixParams_l22d3bc {
    u8 unk_0x0[0x54];
};

struct UnkAtkMixSource_l22d3bc;

struct UnkAtkEmitter_l22d3bc {
    UnkAtkEmitterVoice_l22d3bc voices[2];
    u8 pad_0x1c0[0x4];
    s32 voice_count;  // 0x1c4
    u8 pad_0x1c8[0x10];
    bool active;       // 0x1d8
    bool start;        // 0x1d9
    bool started;      // 0x1da
    bool pause;        // 0x1db
    bool pausing;      // 0x1dc
    u8 pad_0x1dd[0xb];
    u16 dirty;  // 0x1e8: 1 start, 2 pause, 4 and 8 the parameters
    u8 pad_0x1ea[0x2];
    f32 pitch;   // 0x1ec
    f32 volume;  // 0x1f0
    u8 pad_0x1f4[0x18];
    UnkAtkMixParams_l22d3bc params;   // 0x20c
    UnkAtkMixSource_l22d3bc* source;  // 0x260
};
static_assert(__builtin_offsetof(UnkAtkEmitter_l22d3bc, dirty) == 0x1e8, "UnkAtkEmitter_l22d3bc layout");
static_assert(__builtin_offsetof(UnkAtkEmitter_l22d3bc, source) == 0x260, "UnkAtkEmitter_l22d3bc layout");

void fn_710122e0c4(UnkAtkEmitter_l22d3bc* self, UnkAtkMixVolume_l22d3bc* out, const UnkAtkMixParams_l22d3bc* params,
                   const UnkAtkMixSource_l22d3bc* source, s32 channel, bool flag);
void fn_710122e6f0(UnkAtkEmitter_l22d3bc* self, UnkAtkOutputMix_l22d3bc* out, s32 output,
                   const UnkAtkMixParams_l22d3bc* params, const UnkAtkMixSource_l22d3bc* source,
                   const UnkAtkMixVolume_l22d3bc* volume);
struct UnkAtkRamp_b0148;
f32 fn_710121535c(UnkAtkRamp_b0148* self);
void fn_7101230400(UnkAtkEmitterVoice_l22d3bc* voice);
void fn_7101230368(UnkAtkEmitterVoice_l22d3bc* voice, u32 state);

static inline void SetVolume(UnkAtkEmitter_l22d3bc* self) {
    const f32 volume = self->volume;
    for (s32 i = 0; i < self->voice_count; ++i)
        self->voices[i].volume = volume;
}

static inline void SetMix(UnkAtkEmitter_l22d3bc* self) {
    for (s32 i = 0; i < self->voice_count; ++i) {
        UnkAtkMixVolume_l22d3bc volume;
        fn_710122e0c4(self, &volume, &self->params, self->source, i, false);
        UnkAtkOutputMix_l22d3bc mix = {};
        fn_710122e6f0(self, &mix, 0, &self->params, self->source, &volume);
        self->voices[i].mix = mix;
    }
}

static inline void SetPitch(UnkAtkEmitter_l22d3bc* self) {
    const f32 pitch = self->pitch * fn_710121535c(static_cast<UnkAtkRamp_b0148*>(fn_71001039f8()));
    for (s32 i = 0; i < self->voice_count; ++i)
        self->voices[i].pitch = pitch;
}

static inline void SetState(UnkAtkEmitter_l22d3bc* self, u32 state) {
    for (s32 i = 0; i < self->voice_count; ++i)
        fn_7101230368(&self->voices[i], state);
}

enum UnkAtkCommand_l22d3bc { kNone, kPlay, kPause };

void fn_710122d3bc(UnkAtkEmitter_b0147* e) {
    UnkAtkEmitter_l22d3bc* self = reinterpret_cast<UnkAtkEmitter_l22d3bc*>(e);
    if (!self->active)
        return;

    UnkAtkCommand_l22d3bc command = kNone;
    if (self->dirty & 1) {
        if (self->start && !self->started) {
            SetVolume(self);
            SetMix(self);
            SetPitch(self);
            command = kPlay;
            self->started = true;
            self->dirty &= ~0xd;
        }
    }
    if (self->started && (self->dirty & 2) && self->start) {
        command = self->pause ? kPause : kPlay;
        self->pausing = self->pause;
        self->dirty &= ~2;
    }

    for (s32 i = 0; i < self->voice_count; ++i)
        fn_7101230400(&self->voices[i]);

    switch (command) {
    case kPause:
        SetState(self, 2);
        break;
    case kPlay:
        SetState(self, 0);
        break;
    default:
        break;
    }
}
