// media::CMovieAudioStreamNx (unit 326): feeds the oldest decoded audio buffer to the audio output
// (upmixing and resampling it as needed), advances the movie clock and recycles the buffer.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>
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
#include "base/UnkDefaultAllocator.h"
#include "base/global/CRntVector.h"
#include "game/UnkMutexLock.h"
#include "game/UnkTU0.h"
#include "game/UnkTU58.h"
#include "game/media/MovieBuffer.h"
#include "game/media/UnkMedia324.h"
#include "types.h"

namespace nn::audio {
struct AudioOutBuffer {
    u8 storage[0x28];
};
struct ResamplerType {
    u8 storage[0x20];
};
size_t GetSampleByteSize(SampleFormat format);
s32 ProcessResamplerBuffer(ResamplerType* resampler, s32* outSampleCount, s16* out, size_t outSize, const s16* in,
                           s32 inSampleCount);
void SetAudioOutBufferInfo(AudioOutBuffer* buffer, void* data, size_t bufferSize, size_t dataSize);
bool AppendAudioOutBuffer(AudioOut* out, AudioOutBuffer* buffer);
AudioOutBuffer* GetReleasedAudioOutBuffer(AudioOut* out);
void* GetAudioOutBufferDataPointer(const AudioOutBuffer* buffer);
size_t GetAudioOutBufferDataSize(const AudioOutBuffer* buffer);
s32 GetResamplerOutputSampleCount(const ResamplerType* resampler, s32 inSampleCount);
}  // namespace nn::audio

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

struct UnkMovieAudioStream_7100221d48 {
    u8 pad_0x0[0x30];
    UnkMedia324* movie;  // 0x30
    u8 pad_0x38[0x10];
    s64 played_time;  // 0x48
    u8 pad_0x50[0xbd0];
    UnkMovieAudioOut* audio;  // 0xc20
    u8 pad_0xc28[4];
    s32 sample_rate;  // 0xc2c
    s32 channels;     // 0xc30
    u8 pad_0xc34[8];
    s32 frame_size;  // 0xc3c
    s64 time;        // 0xc40
    u8 pad_0xc48[0x28];
    base::global::CRntVector<movie::Buffer> queued;   // 0xc70
    base::global::CRntVector<movie::Buffer> pending;  // 0xc98
    u8 pad_0xcc0[8];
    s64 field_0xcc8;
    size_t out_buffer_size;   // 0xcd0
    nn::os::MutexType mutex;  // 0xcd8
    s64 field_0xcf8;
    s64 field_0xd00;
    s64 field_0xd08;
    bool resample;  // 0xd10
    bool upmix;     // 0xd11
    u8 pad_0xd12[6];
    s16* scratch;  // 0xd18
};
static_assert(__builtin_offsetof(UnkMovieAudioStream_7100221d48, audio) == 0xc20, "layout");
static_assert(__builtin_offsetof(UnkMovieAudioStream_7100221d48, queued) == 0xc70, "layout");
static_assert(__builtin_offsetof(UnkMovieAudioStream_7100221d48, field_0xcc8) == 0xcc8, "layout");
static_assert(__builtin_offsetof(UnkMovieAudioStream_7100221d48, field_0xcf8) == 0xcf8, "layout");
static_assert(__builtin_offsetof(UnkMovieAudioStream_7100221d48, scratch) == 0xd18, "layout");

struct UnkMovieClock_b50;
struct UnkMovieAudioStreamDrain;
struct UnkMovieAudioStream_b68a1;
struct UnkMovieVideoStreamNx_l226b70;

void fn_71002222c0(UnkMovieAudioStreamDrain* self);
void fn_710021ba40(UnkMovieVideoStreamNx_l226b70* self);
void fn_7100220710(void* part, s64 position);
bool fn_710022073c(UnkMovieClock_b50* self, s64 time, s64 at, s64 limit);

// An output buffer the hardware has finished with, and its storage (none: null and 0).
static inline nn::audio::AudioOutBuffer* TakeReleasedBuffer(UnkMovieAudioOut* audio, s16** data, size_t* size) {
    nn::audio::AudioOutBuffer* buffer = nn::audio::GetReleasedAudioOutBuffer(&audio->out);
    if (buffer != nullptr) {
        *data = static_cast<s16*>(nn::audio::GetAudioOutBufferDataPointer(buffer));
        *size = nn::audio::GetAudioOutBufferDataSize(buffer);
    } else {
        *data = nullptr;
        *size = 0;
    }
    return buffer;
}

// Bytes the resampler writes for one full input buffer, rounded up to a page.
static inline size_t ResampledBufferSize(UnkMovieAudioOut* audio) {
    const s32 input = audio->buffer_size / audio->sample_size;
    const s32 samples = nn::audio::GetResamplerOutputSampleCount(&audio->resampler, input);
    return ((s64)samples * audio->channel_count * sizeof(s16) + 0xfff) & ~(size_t)0xfff;
}

// Resamples `size` bytes of `in` into `out`; returns the bytes written.
static inline size_t Resample(UnkMovieAudioOut* audio, const s16* in, size_t size, s16* out) {
    if (in == nullptr || out == nullptr)
        return 0;
    s32 samples = 0;
    if (!audio->resampling)
        return 0;
    const size_t outSize = ResampledBufferSize(audio);
    nn::audio::ProcessResamplerBuffer(&audio->resampler, &samples, out, outSize, in,
                                      size / (audio->input_channels * sizeof(s16)));
    return static_cast<s32>(samples * audio->input_channels * nn::audio::GetSampleByteSize(audio->format));
}

static inline void EraseFirst(base::global::CRntVector<movie::Buffer>& buffers) {
    if (buffers.count == 0)
        return;
    buffers.data[0].~Buffer();
    for (u32 i = 0; i < buffers.count - 1; ++i) {
        movie::Buffer* to = buffers.data + i;
        new (to) movie::Buffer(static_cast<movie::Buffer&&>(to[1]));
        (buffers.data + i)[1].~Buffer();
    }
    buffers.count = buffers.count - 1;
}

s32 fn_7100221d48(UnkMovieAudioStream_b68a1* stream) {
    UnkMovieAudioStream_7100221d48* self = reinterpret_cast<UnkMovieAudioStream_7100221d48*>(stream);
    UnkMutexLock lock(&self->mutex);
    fn_71002222c0(reinterpret_cast<UnkMovieAudioStreamDrain*>(self));
    if (self->pending.count == 0)
        return 0;

    movie::Buffer* buffer = &self->pending.data[0];
    const s16* src = reinterpret_cast<const s16*>(buffer->Base());
    s32 size = buffer->Size();
    u32 flags = buffer->GetUint32Data();
    s64 time = buffer->GetInt64Data();
    void* base = buffer->Base();
    u64 capacity = buffer->Capacity();
    if (src != nullptr && size != 0) {
        s16* data = nullptr;
        size_t dataSize = 0;
        nn::audio::AudioOutBuffer* out = TakeReleasedBuffer(self->audio, &data, &dataSize);
        if (data == nullptr || dataSize == 0)
            return 0x100e;

        self->time = time;
        if (self->field_0xcf8 == -1) {
            fn_7100220710(self->movie->field_0xae0, time);
            self->field_0xcf8 = self->time;
        }
        if (self->field_0xcf8 >= 0) {
            s64 now = fn_7100080b7c(g_unk_7101d47328);
            s64 first = self->field_0xcf8;
            if (self->field_0xd00 == -1)
                self->field_0xd00 = now;
            s64 played = self->field_0xd08 * 1000000 / self->sample_rate;
            s64 elapsed = now - self->field_0xd00;
            if (elapsed > played)
                elapsed = played;
            s64 position = elapsed + first;
            fn_710022073c(reinterpret_cast<UnkMovieClock_b50*>(self->movie->field_0xae0), position, now, self->time);
            if (self->field_0xd00 == -1) {
                self->field_0xd00 = fn_7100080b7c(g_unk_7101d47328);
                fn_7100220710(self->movie->field_0xae0, self->field_0xcf8);
            }
        }

        size_t bytes = size;
        bool upmixed = false;
        if (self->upmix) {
            // Mono: every sample goes to all channels, into the scratch buffer when it is resampled afterwards.
            s16* dst = self->resample ? self->scratch : data;
            for (size_t i = 0; i < bytes / 2; ++i) {
                for (s32 c = 0; c < self->channels; ++c)
                    dst[c] = src[i];
                dst += self->channels;
            }
            bytes *= self->channels;
            if (self->resample)
                src = self->scratch;
            upmixed = true;
        }
        size_t outSize = self->out_buffer_size;
        if (self->resample) {
            bytes = Resample(self->audio, src, bytes, data);
            if (self->audio->resampling)
                outSize = ResampledBufferSize(self->audio);
        } else if (!upmixed) {
            __builtin_memcpy(data, src, bytes);
        }

        self->field_0xd08 += bytes / self->frame_size;
        u64 ms = bytes * 1000 / self->frame_size / self->sample_rate;
        s32 frames = (s32)__builtin_ceil(ms / 8.3333);
        self->field_0xcc8 = (s64)(ms / frames) / 2;
        self->played_time = self->time;
        if (outSize != 0 && data != nullptr) {
            UnkMovieAudioOut* audio = self->audio;
            nn::audio::SetAudioOutBufferInfo(out, data, outSize, bytes);
            nn::audio::AppendAudioOutBuffer(&audio->out, out);
        }

        // The fed buffer's storage goes back to the queue.
        movie::Buffer recycled(base, capacity);
        self->queued.EmplaceBack(static_cast<movie::Buffer&&>(recycled));
        EraseFirst(self->pending);
        if (flags == 4)
            fn_710021ba40(reinterpret_cast<UnkMovieVideoStreamNx_l226b70*>(self));
    } else if (flags == 4) {
        fn_710021ba40(reinterpret_cast<UnkMovieVideoStreamNx_l226b70*>(self));
    }
    return 0;
}
