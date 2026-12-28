// nn::atk unit 2772: takes an audio voice slot for a sound voice by its sample mode, routes it to the owner's
// mix and keeps the voice's node id. Answers whether a slot was available.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <stddef.h>

#ifdef NNSDK
#include <nn/audio/audio_SampleFormat.h>
#else
// The port's runtime has no audio_SampleFormat.h; the three formats used here.
namespace nn::audio {
enum SampleFormat : int { SampleFormat_PcmInt8 = 1, SampleFormat_PcmInt16 = 2, SampleFormat_Adpcm = 6 };
}  // namespace nn::audio
#endif

#include "base/global/CStrId.h"
#include "game/UnkTU99.h"
#include "types.h"

namespace nn::audio {
struct AudioRendererConfig;
struct VoiceType {
    // How the voice's source is resampled; the values' names are not known.
    enum SrcQuality {
        SrcQuality_0,
        SrcQuality_1,
    };
};
struct FinalMixType;
struct SubMixType;
bool AcquireVoiceSlot(AudioRendererConfig* config, VoiceType* voice, s32 sample_rate, s32 channel_count,
                      SampleFormat format, s32 priority, const void* buffer, size_t buffer_size);
void SetVoiceSrcQuality(VoiceType* voice, VoiceType::SrcQuality quality);
void SetVoiceDestination(AudioRendererConfig* config, VoiceType* voice, FinalMixType* mix);
void SetVoiceDestination(AudioRendererConfig* config, VoiceType* voice, SubMixType* mix);
u32 GetVoiceNodeId(const VoiceType* voice);
}  // namespace nn::audio

namespace nn::detail {
[[noreturn]] void UnexpectedDefaultImpl(const char* a, const char* b, s32 c);
}  // namespace nn::detail

struct UnkAtkMixOwner_l22f5f8 {
    virtual s32 Kind();  // 0x0
    u8 pad_0x8[0x38];
    u8 final_mix[0x10];  // 0x40
    u8 sub_mix[0x10];    // 0x50
};

struct UnkAtkSoundVoice_l22f5f8 {
    u8 pad_0x0[0x20];
    u8 voice[0x8];  // 0x20, nn::audio::VoiceType
    u8 pad_0x28[0x7c];
    s32 priority;  // 0xa4
    u8 pad_0xa8[0x4];
    s32 sample_rate;  // 0xac
    s32 mode;         // 0xb0
    u8 pad_0xb4[0xc];
    UnkAtkMixOwner_l22f5f8* owner;  // 0xc0
    u8 pad_0xc8[0x20];
    u32 node_id;  // 0xe8
};

struct UnkAtkSystemFlags_l22f5f8 {
    u8 pad_0x0[0x958];
    u8 quality_flag;  // 0x958
};

static inline nn::audio::AudioRendererConfig* Config() {
    return reinterpret_cast<nn::audio::AudioRendererConfig*>(static_cast<u8*>(fn_71001039f8()) + 0x18);
}

static inline nn::audio::VoiceType* Voice(UnkAtkSoundVoice_l22f5f8* self) {
    return reinterpret_cast<nn::audio::VoiceType*>(self->voice);
}

bool fn_710122f5f8(UnkAtkSoundVoice_l22f5f8* self) {
    const void* buffer = nullptr;
    size_t buffer_size = 0;
    nn::audio::SampleFormat format = nn::audio::SampleFormat_PcmInt16;
    switch (self->mode) {
    case 0:
        format = nn::audio::SampleFormat_PcmInt8;
        break;
    case 2:
        buffer = self;
        buffer_size = 0x20;
        format = nn::audio::SampleFormat_Adpcm;
        break;
    }
    s32 priority = self->priority;
    priority = priority == 0xff ? 0 : 0xff - priority;
    if (!nn::audio::AcquireVoiceSlot(Config(), Voice(self), self->sample_rate, 1, format, priority, buffer,
                                     buffer_size))
        return false;
    if (static_cast<UnkAtkSystemFlags_l22f5f8*>(fn_71001039f8())->quality_flag)
        nn::audio::SetVoiceSrcQuality(Voice(self), nn::audio::VoiceType::SrcQuality_1);
    switch (self->owner->Kind()) {
    case 0:
        nn::audio::SetVoiceDestination(Config(), Voice(self),
                                       reinterpret_cast<nn::audio::SubMixType*>(self->owner->sub_mix));
        break;
    case 1:
        nn::audio::SetVoiceDestination(Config(), Voice(self),
                                       reinterpret_cast<nn::audio::FinalMixType*>(self->owner->final_mix));
        break;
    default:
        nn::detail::UnexpectedDefaultImpl(g_empty_text, g_empty_text, 0);
    }
    self->node_id = nn::audio::GetVoiceNodeId(Voice(self));
    return true;
}
