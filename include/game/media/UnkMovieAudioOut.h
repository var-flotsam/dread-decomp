#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <stddef.h>

#ifdef NNSDK
#include <nn/audio/audio_SampleFormat.h>
#else
// The port's runtime has no audio_SampleFormat.h; only the type is used here.
namespace nn::audio {
enum SampleFormat : int;
}  // namespace nn::audio
#endif

#include "base/AudioOut.h"
#include "types.h"

// The audio output types; the matching build's SDK headers have none (as in src/base/snd/CSoundSystemATK.cpp).
namespace nn::audio {
struct AudioOutBuffer {
    u8 storage[0x28];
};
struct ResamplerType {
    u8 storage[0x20];
};
}  // namespace nn::audio

// The audio output media::CMovieAudioStreamNx opens and feeds.
struct UnkMovieAudioOut {
    s32 channel_count;  // 0x0
    s32 sample_rate;    // 0x4
    s32 field_0x8;
    s32 field_0xc;
    u8 pad_0x10[8];
    size_t sample_size;  // 0x18
    size_t buffer_size;  // 0x20
    nn::audio::AudioOutBuffer buffers[4];  // 0x28
    nn::audio::AudioOut out;               // 0xc8
    nn::audio::SampleFormat format;        // 0x230
    u8 pad_0x234[4];
    nn::audio::ResamplerType resampler;  // 0x238
    void* in_buffers[4];                 // 0x258
    void* resampler_work;                // 0x278
    void* out_buffers[4];                // 0x280
    s32 input_rate;                      // 0x2a0
    s32 input_channels;                  // 0x2a4
    u8 pad_0x2a8[9];
    bool opened;      // 0x2b1
    bool resampling;  // 0x2b2
};
static_assert(__builtin_offsetof(UnkMovieAudioOut, format) == 0x230, "layout");
static_assert(__builtin_offsetof(UnkMovieAudioOut, opened) == 0x2b1, "layout");
