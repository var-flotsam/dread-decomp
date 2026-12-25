// Unit 2772 (nn::atk wrappers): sets a voice's mix volumes on its final or sub mix from a table of gains.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "game/UnkTU2772.h"
#include "game/UnkTU99.h"
#include "types.h"

namespace nn::audio {
struct VoiceType;
struct FinalMixType;
struct SubMixType;
void SetVoiceMixVolume(VoiceType* voice, FinalMixType* destination, f32 volume, s32 source, s32 destination_index);
void SetVoiceMixVolume(VoiceType* voice, SubMixType* destination, f32 volume, s32 source, s32 destination_index);
}  // namespace nn::audio

namespace nn::detail {
[[noreturn]] void UnexpectedDefaultImpl(const char* a, const char* b, s32 c);
}  // namespace nn::detail

struct UnkAtkMixTarget_l22faa0 {
    virtual s32 Kind() = 0;          // 0x0
    virtual s32 Channels() = 0;      // 0x8
    virtual s32 Count() = 0;         // 0x10
    u8 pad_0x8[0x38];
    u8 final_mix[0x10];              // 0x40
    u8 sub_mix[0x10];                // 0x50
};

struct UnkAtkSystemFlag_l22faa0 {
    u8 pad_0x0[0x950];
    bool field_0x950;
};

// The members this function reads of an UnkAtkVoice.
struct UnkAtkVoiceMix_l22faa0 {
    u8 pad_0x0[0x20];
    u8 voice[0xa0];                    // 0x20
    UnkAtkMixTarget_l22faa0* target;   // 0xc0
};

inline f32 Clamp(f32 v, f32 lo, f32 hi) {
    if (!(v >= lo))
        return lo;
    return __builtin_fminf(v, hi);
}

void fn_710122faa0(UnkAtkVoice* base_voice, void* table, u32 mode) {
    UnkAtkVoiceMix_l22faa0* self = reinterpret_cast<UnkAtkVoiceMix_l22faa0*>(base_voice);
    const f32* gains = static_cast<const f32*>(table);
    s32 sources = 1;
    if (static_cast<UnkAtkSystemFlag_l22faa0*>(fn_71001039f8())->field_0x950)
        sources = self->target->Count();
    const s32 channels = self->target->Channels();
    if (sources < 1 || channels < 1)
        return;
    nn::audio::VoiceType* voice = reinterpret_cast<nn::audio::VoiceType*>(self->voice);
    for (s32 i = 0; i != sources; i++) {
        for (s32 j = 0; j != channels; j++) {
            const s32 index = i * self->target->Channels() + j;
            f32 volume = 0.0f;
            if (mode == 2 || static_cast<u32>(j) <= 1) {
                const f32 gain = gains[index];
                volume = Clamp(gain, -128.0f, 128.0f);
            }
            const s32 kind = self->target->Kind();
            if (kind != 0) {
                if (kind != 1)
                    nn::detail::UnexpectedDefaultImpl(g_empty_text, g_empty_text, 0);
                nn::audio::SetVoiceMixVolume(voice, reinterpret_cast<nn::audio::FinalMixType*>(self->target->final_mix), volume, 0, index);
            } else {
                nn::audio::SetVoiceMixVolume(voice, reinterpret_cast<nn::audio::SubMixType*>(self->target->sub_mix), volume, 0, index);
            }
        }
    }
}
