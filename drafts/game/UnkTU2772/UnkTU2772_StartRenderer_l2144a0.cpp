// nn::atk unit 2772: starts the sound system: opens the audio renderer with the settings, carves its buffers out of
// the caller's memory, adds the sinks, the voice pool and the sub mixes the settings ask for, and routes the
// mixes to the final one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <nn/audio.h>
#include <nn/nn_Result.h>
#include <nn/os.h>

#include <atomic>

#include "base/global/CStrId.h"
#include "game/UnkTU2772.h"
#include "types.h"

namespace nn::audio {
Result OpenAudioRenderer(AudioRendererHandle* handle, nn::os::SystemEvent* event, const AudioRendererParameter& parameter,
                         void* buffer, size_t buffer_size);
void SetDownMixParameter(DeviceSinkType* sink, const DeviceSinkType::DownMixParameter* parameter);
void SetDownMixParameterEnabled(DeviceSinkType* sink, bool enabled);
}  // namespace nn::audio

namespace nn::diag::detail {
[[noreturn]] void AbortImpl(const char* condition, const char* function, const char* file, s32 line);
[[noreturn]] void AbortImpl(const char* condition, const char* function, const char* file, s32 line,
                            const Result* result, const char* format, ...);
}  // namespace nn::diag::detail

struct UnkAtkTask;
struct UnkAtkRenderer_b0148;
struct UnkAtkLowVoicePool_l22fe0c;

struct UnkAtkSettings_l2144a0 {
    u32 sample_rate;       // 0x0
    u32 effect_count;      // 0x4
    u32 voice_count;       // 0x8
    u32 record_frames;     // 0xc
    u32 sub_mix_count;     // 0x10
    u32 mix_buffer_count;  // 0x14
    bool profiles;         // 0x18
    bool has_bank_b;       // 0x19
    bool has_bank_c;       // 0x1a
    bool has_effects;      // 0x1b
    bool has_record_sink;  // 0x1c
    bool has_output_sink;  // 0x1d
    bool has_sub_mixes;    // 0x1e
    bool is_stereo;        // 0x1f
    bool field_0x20;
    bool drops_voices;  // 0x21
    bool down_mixes;    // 0x22
    bool field_0x23;
    bool field_0x24;
    bool field_0x25;
    bool field_0x26;
    bool runs_manually;  // 0x27
    u8 pad_0x28;
    bool field_0x29;
    bool field_0x2a;
};

struct UnkAtkSystem_l2144a0 {
    bool is_running;  // 0x0
    u8 pad_0x1[0x7];
    nn::audio::AudioRendererHandle renderer;  // 0x8
    nn::audio::AudioRendererConfig config;    // 0x18
    u8 pad_0x88[0x8];
    u8 event[0x30];     // 0x90
    u32 update_errors;  // 0xc0
    u8 pad_0xc4[0x4];
    std::atomic<u64> updates;  // 0xc8
    void* renderer_buffer;     // 0xd0
    void* config_buffer;       // 0xd8
    u8 pad_0xe0[0x4];
    u32 output_mode;  // 0xe4
    u8 pad_0xe8[0x28];
    const void* slots[128];  // 0x110
    u8 line_devices[32];     // 0x510
    u8 voice_pool[0x28];     // 0x530
    u8 final_mix[0x40];      // 0x558
    nn::audio::FinalMixType final_mix_handle;  // 0x598
    u8 pad_0x5a0[0x8];
    u8 bank_a[0xf8];                           // 0x5a8
    u8 bank_b[0xf8];                           // 0x6a0
    u8 bank_c[0xf8];                           // 0x798
    u8 pad_0x890[0x30];
    nn::audio::AudioRendererParameter parameter;  // 0x8c0
    nn::audio::DeviceSinkType device_sink;        // 0x8f8
    u8 pad_0x900[0x50];
    bool has_effects;    // 0x950
    bool has_sub_mixes;  // 0x951
    bool has_bank_b;     // 0x952
    bool has_bank_c;     // 0x953
    bool is_stereo;      // 0x954
    bool field_0x955;
    bool field_0x956;
    bool field_0x957;
    bool field_0x958;
    u8 pad_0x959[0xb7];
    u8 record_task[0x8];    // 0xa10
    void* record_buffer;    // 0xa18
    u8 pad_0xa20[0x8];
    void* record_end;        // 0xa28
    size_t record_size;      // 0xa30
    u8 pad_0xa38[0x10];
    u8 output_task[0x8];  // 0xa48
    void* output_buffer;  // 0xa50
    size_t output_size;   // 0xa58
    u8 pad_0xa60[0x4];
    bool field_0xa64;
    bool field_0xa65;
    bool field_0xa66;

    s32 ChannelCount() const { return is_stereo ? 2 : 6; }
};
static_assert(__builtin_offsetof(UnkAtkSystem_l2144a0, voice_pool) == 0x530, "voice_pool offset");
static_assert(__builtin_offsetof(UnkAtkSystem_l2144a0, final_mix_handle) == 0x598, "final_mix_handle offset");
static_assert(__builtin_offsetof(UnkAtkSystem_l2144a0, bank_a) == 0x5a8, "bank_a offset");
static_assert(__builtin_offsetof(UnkAtkSystem_l2144a0, device_sink) == 0x8f8, "device_sink offset");
static_assert(__builtin_offsetof(UnkAtkSystem_l2144a0, record_task) == 0xa10, "record_task offset");
static_assert(__builtin_offsetof(UnkAtkSystem_l2144a0, output_size) == 0xa58, "output_size offset");

extern const s8 g_unk_710164d63a[] __attribute__((visibility("hidden")));
extern u64 g_unk_7101cb79d0[10] __attribute__((visibility("hidden")));

void fn_7101213dd8(UnkAtkRenderer_b0148* self);
void fn_7101213e74(UnkAtkRenderer_b0148* self, u32 flags);
void fn_7101213f20(UnkAtkTaskManager* self, UnkAtkTask* task, void* a, void* b, u32 flags);
void fn_7101214bd0(void* mixer, u32 value, u32 index);
s64 fn_710122fdf4(s32 n);
void fn_710122fe0c(UnkAtkLowVoicePool_l22fe0c* self, s32 count, void* buffer, u64 buffer_size);
u64 fn_7101236518(bool flag);
void fn_7101236524(void* mix, nn::audio::AudioRendererConfig* config, s32 channel_count, bool has_effects, void* buffer,
                   u64 buffer_size);
u64 fn_710123733c(u32 a, u32 b, u32 c, u32 d, bool e, u32 f);
void fn_71012373ac(void* bank, u32 a, u32 b, u32 c, u32 d, bool e, u32 f, void* buffer, u64 buffer_size);
void fn_7101237f3c(void* bank, void* destination);
void fn_7101238154(void* bank, f32 volume, s32 bus, s32 index);
void fn_71012383e4(void* bank, bool enabled);

static inline u8* AlignUp(void* p, u64 alignment) {
    return reinterpret_cast<u8*>((reinterpret_cast<u64>(p) + alignment - 1) & ~(alignment - 1));
}

static inline u64 AlignUp(u64 size, u64 alignment) {
    return (size + alignment - 1) & ~(alignment - 1);
}

// Builds the sub mix banks in what is left of the buffer and routes each to the final mix.
static inline void InitSubMixes(UnkAtkSystem_l2144a0* self, const UnkAtkSettings_l2144a0* settings, bool has_effects,
                                u8* cur) {
    const u32 bank_a_buses = settings->has_effects ? 4 : 1;
    const s32 channel_count = self->ChannelCount();
    const bool field_0x24 = settings->field_0x24;
    const bool has_bank_c = settings->has_bank_c;

    const u64 bank_a_size = fn_710123733c(bank_a_buses, channel_count, 1, channel_count, has_effects, 1);
    fn_71012373ac(self->bank_a, bank_a_buses, channel_count, 1, channel_count, has_effects, 1, cur, bank_a_size);
    fn_71012383e4(self->bank_a, field_0x24);
    cur += bank_a_size;

    if (has_bank_c) {
        cur = AlignUp(cur, 8);
        const u64 bank_c_size = fn_710123733c(1, channel_count, 1, channel_count, has_effects, 1);
        fn_71012373ac(self->bank_c, 1, channel_count, 1, channel_count, has_effects, 1, cur, bank_c_size);
        fn_71012383e4(self->bank_c, field_0x24);
        cur += bank_c_size;
        fn_7101237f3c(self->bank_a, self->bank_c);
        fn_7101237f3c(self->bank_c, self->final_mix);
        for (u32 i = 0; i < bank_a_buses; ++i)
            fn_7101238154(self->bank_a, 1.0f, i, 0);
        fn_7101238154(self->bank_c, 1.0f, 0, 0);
    } else {
        fn_7101237f3c(self->bank_a, self->final_mix);
        for (u32 i = 0; i < bank_a_buses; ++i)
            fn_7101238154(self->bank_a, 1.0f, i, 0);
    }

    if (settings->has_bank_b) {
        cur = AlignUp(cur, 8);
        const u64 bank_b_size = fn_710123733c(3, 2, 1, channel_count, has_effects, 1);
        fn_71012373ac(self->bank_b, 3, 2, 1, channel_count, has_effects, 1, cur, bank_b_size);
        fn_71012383e4(self->bank_b, field_0x24);
        fn_7101237f3c(self->bank_b, self->final_mix);
        for (s32 i = 0; i < 3; ++i)
            fn_7101238154(self->bank_b, 1.0f, i, 0);
    }
}

nn::Result fn_71012144a0(UnkAtkSystem_l2144a0* self, void* renderer_buffer, size_t renderer_buffer_size,
                         void* voice_buffer, size_t voice_buffer_size, void* output_buffer, size_t output_buffer_size,
                         const UnkAtkSettings_l2144a0* settings) {
    if (self->is_running)
        return nn::result::detail::ConstructResult(0x2d1);

    self->has_effects = settings->has_effects;
    self->has_sub_mixes = settings->has_sub_mixes;
    self->has_bank_b = settings->has_bank_b;
    self->has_bank_c = settings->has_bank_c;
    self->is_stereo = settings->is_stereo;
    self->field_0x957 = settings->field_0x29;

    nn::audio::AudioRendererParameter& parameter = self->parameter;
    nn::audio::InitializeAudioRendererParameter(&parameter);
    parameter.sampleRate = settings->sample_rate;
    parameter.sampleCount = settings->sample_rate * 5 / 1000;
    parameter.mixBufferCount = settings->mix_buffer_count;
    parameter.subMixCount = settings->sub_mix_count;
    parameter.voiceCount = settings->voice_count;
    parameter.sinkCount = 1;
    parameter.effectCount = settings->effect_count + 4;
    parameter.performanceFrameCount = 0;
    parameter.isVoiceDropEnabled = settings->drops_voices;
    if (settings->profiles)
        parameter.performanceFrameCount = 3;
    if (!settings->has_effects)
        parameter.effectCount = 0;
    s32 sink_count = 2;
    if (settings->has_record_sink) {
        parameter.sinkCount = sink_count;
        sink_count = 3;
    }
    if (settings->has_output_sink)
        parameter.sinkCount = sink_count;
    if (settings->runs_manually) {
        parameter.renderingDevice = nn::audio::AudioRendererRenderingDevice_Cpu;
        parameter.executionMode = nn::audio::AudioRendererExecutionMode_ManualExecution;
    }
    if (!nn::audio::IsValidAudioRendererParameter(parameter))
        nn::diag::detail::AbortImpl(g_empty_text, g_empty_text, g_empty_text, 0);

    const size_t work_size = nn::audio::GetAudioRendererWorkBufferSize(parameter);
    self->renderer_buffer = renderer_buffer;
    nn::Result result = nn::audio::OpenAudioRenderer(&self->renderer, reinterpret_cast<nn::os::SystemEvent*>(self->event),
                                                     parameter, renderer_buffer, work_size);
    if (result.IsFailure()) {
        self->renderer_buffer = nullptr;
        return result;
    }
    self->updates.store(0, std::memory_order_release);

    u8* config_buffer = static_cast<u8*>(renderer_buffer) + work_size;
    const size_t config_size = nn::audio::GetAudioRendererConfigWorkBufferSize(parameter);
    self->config_buffer = config_buffer;
    u8* cur = config_buffer + config_size;
    nn::audio::InitializeAudioRendererConfig(&self->config, parameter, config_buffer, config_size);

    const bool has_effects = self->has_effects;
    const u64 final_mix_size = fn_7101236518(has_effects);
    fn_7101236524(self->final_mix, &self->config, self->ChannelCount(), has_effects, cur, final_mix_size);
    if (!settings->runs_manually) {
        nn::audio::AddDeviceSink(&self->config, &self->device_sink, &self->final_mix_handle, g_unk_710164d63a,
                                 self->ChannelCount(), "MainAudioOut");
        if (settings->down_mixes) {
            const nn::audio::DeviceSinkType::DownMixParameter down_mix = {{1.0f, 0.0f, 0.0f, 1.0f}};
            nn::audio::SetDownMixParameter(&self->device_sink, &down_mix);
            nn::audio::SetDownMixParameterEnabled(&self->device_sink, true);
        } else {
            nn::audio::SetDownMixParameterEnabled(&self->device_sink, false);
        }
    }
    cur += final_mix_size;

    if (settings->has_record_sink) {
        u8* buffer = AlignUp(cur, 0x1000);
        const size_t size = nn::audio::GetRequiredBufferSizeForCircularBufferSink(
            &parameter, self->ChannelCount(), settings->record_frames, nn::audio::SampleFormat_PcmInt16);
        const size_t aligned_size = AlignUp(size, 0x1000);
        self->record_size = size;
        self->record_buffer = buffer;
        fn_7101213f20(reinterpret_cast<UnkAtkTaskManager*>(self), reinterpret_cast<UnkAtkTask*>(self->record_task), buffer,
                      reinterpret_cast<void*>(aligned_size), 0);
        fn_7101213dd8(reinterpret_cast<UnkAtkRenderer_b0148*>(self));
        cur = buffer + aligned_size;
        self->record_end = cur;
        cur += self->record_size;
    }
    if (settings->has_output_sink) {
        u8* buffer = AlignUp(output_buffer, 0x1000);
        const size_t size = nn::audio::GetRequiredBufferSizeForCircularBufferSink(
            &parameter, self->ChannelCount(), settings->record_frames, nn::audio::SampleFormat_PcmInt16);
        const size_t aligned_size = AlignUp(size, 0x1000);
        self->output_size = size;
        self->output_buffer = buffer;
        fn_7101213f20(reinterpret_cast<UnkAtkTaskManager*>(self), reinterpret_cast<UnkAtkTask*>(self->output_task), buffer,
                      reinterpret_cast<void*>(aligned_size), 0);
        fn_7101213e74(reinterpret_cast<UnkAtkRenderer_b0148*>(self), 1);
    }

    self->field_0x956 = settings->field_0x23;
    self->field_0x955 = settings->field_0x20;
    self->field_0xa64 = settings->field_0x25;
    self->field_0xa65 = settings->field_0x26;
    self->field_0xa66 = settings->runs_manually;
    self->field_0x958 = settings->field_0x2a;

    {
        alignas(8) u32 update_result = fn_7101214040(reinterpret_cast<UnkAtkTaskManager*>(self));
        if (update_result != 0)
            nn::diag::detail::AbortImpl(g_empty_text, g_empty_text, g_empty_text, 0,
                                        reinterpret_cast<const nn::Result*>(&update_result), g_empty_text);
    }

    const u64 voice_size = fn_710122fdf4(settings->voice_count);
    fn_710122fe0c(reinterpret_cast<UnkAtkLowVoicePool_l22fe0c*>(self->voice_pool), settings->voice_count, voice_buffer,
                  voice_size);
    nn::audio::StartAudioRenderer(self->renderer);
    self->update_errors = 0;

    for (s32 i = 0; i < 128; ++i)
        self->slots[i] = nullptr;
    for (s32 i = 0; i < 10; ++i)
        self->slots[i + 1] = &g_unk_7101cb79d0[i];

    self->output_mode = 2;
    fn_7101214bd0(self, 2, 0);

    self->line_devices[0] = 1;
    for (s32 i = 1; i < 32; ++i)
        self->line_devices[i] = 0;
    self->is_running = true;

    if (self->has_sub_mixes)
        InitSubMixes(self, settings, has_effects, cur);
    return nn::ResultSuccess();
}
