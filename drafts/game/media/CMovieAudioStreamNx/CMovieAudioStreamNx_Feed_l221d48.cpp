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
#include "game/UnkTU0.h"
#include "game/UnkTU58.h"
#include "types.h"

// movie::Buffer as in game/media/MovieBuffer.h, with the accessors this function calls.
namespace movie {
class Buffer {
public:
    Buffer();
    explicit Buffer(u64 size);
    Buffer(void* data, u64 size);
    Buffer(const Buffer& other);
    ~Buffer();
    void SetRange(s32 offset, s32 size);
    void* Base();
    s32 Size();
    u32 GetUint32Data();
    s64 GetInt64Data();
    u64 Capacity();

private:
    u8 storage[0x40];
};
}  // namespace movie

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

struct UnkMovieBufferAllocator {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual void vf_0x38();
    virtual void* Allocate(u64 size, s32 align, s32 tag);  // 0x40
    virtual void Free(void* memory);                        // 0x48
};

struct UnkMovieAudioStream_7100221d48 {
    u8 pad_0x0[0x30];
    char* movie;  // 0x30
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
    movie::Buffer* queue;       // 0xc70
    u32 queue_count;            // 0xc78
    u32 queue_capacity;         // 0xc7c
    u32 queue_grow;             // 0xc80
    u8 pad_0xc84[4];
    s32 queue_tag;                       // 0xc88
    u8 pad_0xc8c[4];
    UnkMovieBufferAllocator* allocator;  // 0xc90
    movie::Buffer* pending;              // 0xc98
    u32 pending_count;                   // 0xca0
    u8 pad_0xca4[0x24];
    s64 field_0xcc8;
    size_t out_buffer_size;  // 0xcd0
    nn::os::MutexType lock;  // 0xcd8
    s64 field_0xcf8;
    s64 field_0xd00;
    s64 field_0xd08;
    bool resample;  // 0xd10
    bool upmix;     // 0xd11
    u8 pad_0xd12[6];
    s16* scratch;  // 0xd18
};
static_assert(__builtin_offsetof(UnkMovieAudioStream_7100221d48, audio) == 0xc20, "layout");
static_assert(__builtin_offsetof(UnkMovieAudioStream_7100221d48, time) == 0xc40, "layout");
static_assert(__builtin_offsetof(UnkMovieAudioStream_7100221d48, field_0xcc8) == 0xcc8, "layout");
static_assert(__builtin_offsetof(UnkMovieAudioStream_7100221d48, field_0xcf8) == 0xcf8, "layout");
static_assert(__builtin_offsetof(UnkMovieAudioStream_7100221d48, scratch) == 0xd18, "layout");

struct UnkMovieClock_b50;

void fn_71002222c0(UnkMovieAudioStream_7100221d48* self);
void fn_710021ba40(UnkMovieAudioStream_7100221d48* self);
void fn_7100220710(void* part, s64 position);
bool fn_710022073c(UnkMovieClock_b50* self, s64 time, s64 at, s64 limit);

namespace {
struct UnkStreamLock {
    explicit UnkStreamLock(nn::os::MutexType* mutex) : mutex(mutex) { fn_710006691c(mutex); }
    ~UnkStreamLock() { fn_7100066920(mutex); }
    nn::os::MutexType* mutex;
};
}  // namespace

// Bytes the resampler writes for one full input buffer, rounded up to a page.
static size_t ResampledBufferSize(UnkMovieAudioOut* audio) {
    s32 samples =
        nn::audio::GetResamplerOutputSampleCount(&audio->resampler, audio->buffer_size / audio->sample_size);
    return ((s64)samples * audio->channel_count * sizeof(s16) + 0xfff) & ~(size_t)0xfff;
}

static s32 FeedLocked(UnkMovieAudioStream_7100221d48* self) {
    fn_71002222c0(self);
    if (self->pending_count == 0)
        return 0;

    movie::Buffer* buffer = self->pending;
    const s16* src = static_cast<const s16*>(buffer->Base());
    s32 size = buffer->Size();
    u32 flags = buffer->GetUint32Data();
    s64 time = buffer->GetInt64Data();
    void* base = buffer->Base();
    u64 capacity = buffer->Capacity();
    if (src == nullptr || size == 0) {
        if (flags == 4)
            fn_710021ba40(self);
        return 0;
    }

    s16* data = nullptr;
    nn::audio::AudioOutBuffer* out = nn::audio::GetReleasedAudioOutBuffer(&self->audio->out);
    if (out == nullptr) {
        data = nullptr;
        return 0x100e;
    }
    data = static_cast<s16*>(nn::audio::GetAudioOutBufferDataPointer(out));
    size_t outCapacity = nn::audio::GetAudioOutBufferDataSize(out);
    if (data == nullptr || outCapacity == 0)
        return 0x100e;

    self->time = time;
    if (self->field_0xcf8 == -1) {
        fn_7100220710(self->movie + 0xae0, time);
        self->field_0xcf8 = self->time;
    }
    if (self->field_0xcf8 >= 0) {
        s64 now = fn_7100080b7c(g_unk_7101d47328);
        s64 start = self->field_0xd00;
        if (start == -1)
            self->field_0xd00 = start = now;
        s64 lead = self->field_0xd08 * 1000000 / self->sample_rate;
        s64 elapsed = now - start;
        if (elapsed > lead)
            elapsed = lead;
        fn_710022073c(reinterpret_cast<UnkMovieClock_b50*>(self->movie + 0xae0), self->field_0xcf8 + elapsed, now,
                      self->time);
        if (self->field_0xd00 == -1) {
            self->field_0xd00 = fn_7100080b7c(g_unk_7101d47328);
            fn_7100220710(self->movie + 0xae0, self->field_0xcf8);
        }
    }

    size_t bytes = size;
    if (self->upmix) {
        // Upmixed samples go to the scratch buffer when they are resampled afterwards.
        s16*& target = self->resample ? self->scratch : data;
        s16* dst = target;
        for (size_t i = 0; i < bytes / 2; ++i) {
            for (s32 c = 0; c < self->channels; ++c)
                dst[c] = src[i];
            dst += self->channels;
        }
        bytes *= self->channels;
        if (self->resample)
            src = self->scratch;
    }
    size_t outSize = self->out_buffer_size;
    if (!self->resample) {
        if (!self->upmix)
            __builtin_memcpy(data, src, bytes);
    } else {
        UnkMovieAudioOut* audio = self->audio;
        size_t inBytes = bytes;
        bytes = 0;
        if (src != nullptr && data != nullptr) {
            s32 outSamples = 0;
            if (audio->resampling) {
                nn::audio::ProcessResamplerBuffer(&audio->resampler, &outSamples, data, ResampledBufferSize(audio),
                                                  src, inBytes / (audio->input_channels * sizeof(s16)));
                s32 written = audio->input_channels * outSamples * nn::audio::GetSampleByteSize(audio->format);
                bytes = written;
                audio = self->audio;
            }
        }
        if (audio->resampling)
            outSize = ResampledBufferSize(audio);
    }

    u64 ms = bytes * 1000 / self->frame_size / self->sample_rate;
    self->field_0xd08 += bytes / self->frame_size;
    s32 chunks = (s32)__builtin_ceil(ms / 8.3333);
    self->field_0xcc8 = (s64)(ms / chunks) / 2;
    self->played_time = self->time;
    if (outSize != 0 && data != nullptr) {
        UnkMovieAudioOut* audio = self->audio;
        nn::audio::SetAudioOutBufferInfo(out, data, outSize, bytes);
        nn::audio::AppendAudioOutBuffer(&audio->out, out);
    }

    // Queue the buffer's storage for reuse, growing the queue as needed.
    movie::Buffer recycled(base, capacity);
    u32 count = self->queue_count;
    u32 queueCapacity = self->queue_capacity;
    u32 newCapacity = queueCapacity;
    if (queueCapacity <= count && self->queue_grow != 0)
        newCapacity = (count / self->queue_grow + 1) * self->queue_grow;
    if ((s32)newCapacity <= (s32)count)
        for (;;) {
        }
    if (queueCapacity < newCapacity) {
        movie::Buffer* items = static_cast<movie::Buffer*>(
            self->allocator->Allocate((u64)newCapacity * sizeof(movie::Buffer), 8, self->queue_tag));
        movie::Buffer* old = self->queue;
        if (old != nullptr) {
            for (u32 i = 0; i < self->queue_count; ++i) {
                new (&items[i]) movie::Buffer(old[i]);
                old[i].~Buffer();
            }
            self->allocator->Free(self->queue);
        }
        self->queue = items;
        self->queue_capacity = newCapacity;
    }
    new (&self->queue[self->queue_count]) movie::Buffer(recycled);
    self->queue_count++;

    // Drop the fed buffer from the front of the pending list.
    if (self->pending_count != 0) {
        self->pending[0].~Buffer();
        for (u64 i = 0; i < self->pending_count - 1; ++i) {
            new (&self->pending[i]) movie::Buffer(self->pending[i + 1]);
            self->pending[i + 1].~Buffer();
        }
        self->pending_count--;
    }

    if (flags == 4)
        fn_710021ba40(self);
    return 0;
}

s32 fn_7100221d48(UnkMovieAudioStream_7100221d48* self) {
    fn_710006691c(&self->lock);
    s32 result = FeedLocked(self);
    fn_7100066920(&self->lock);
    return result;
}
