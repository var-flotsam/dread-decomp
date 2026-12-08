// nn::atk unit: pushes a player's per-channel volumes, send settings and channel mask to its voice,
// raising the dirty flags for whatever changed. Names and layouts are placeholders.
#include "types.h"

// A sized array whose missing entries read as zero.
template <typename T>
struct UnkAtkArray_l22db9c {
    T* data;
    s32 count;

    T Get(s64 i) const { return i < count ? data[i] : T(); }
    void Set(s64 i, T value) {
        if (i < count)
            data[i] = value;
    }
};

struct UnkAtkMask_l22db9c {
    UnkAtkArray_l22db9c<u8> channels;
    u8 enabled;
    f32 gain;
};

struct UnkAtkVoice_l22db9c;
struct UnkAtkSendA_l22db9c;
struct UnkAtkSendB_l22db9c;
struct UnkAtkSendState_l22db9c;

bool fn_710120f368(UnkAtkVoice_l22db9c* voice);
f32 fn_710120f340(UnkAtkVoice_l22db9c* voice, s32 channel);
void fn_710120f378(UnkAtkVoice_l22db9c* voice, s32 channel, f32 value);
bool fn_710120f414(UnkAtkVoice_l22db9c* voice);
UnkAtkSendState_l22db9c* fn_710120f39c(UnkAtkVoice_l22db9c* voice);
bool fn_710120f478(UnkAtkVoice_l22db9c* voice);
UnkAtkMask_l22db9c* fn_710120f424(UnkAtkVoice_l22db9c* voice);

struct UnkAtkOutput_l22db9c {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual s32 GetChannelCount();
};

struct UnkAtkPlayer_l22db9c {
    u8 pad_0x0[0x1e8];
    u16 dirty;
    u8 pad_0x1ea[0x76];
    UnkAtkVoice_l22db9c* voice;
    u8 pad_0x268[0x18];
    UnkAtkOutput_l22db9c* output;
};
static_assert(__builtin_offsetof(UnkAtkPlayer_l22db9c, voice) == 0x260, "voice offset");
static_assert(__builtin_offsetof(UnkAtkPlayer_l22db9c, output) == 0x280, "output offset");

void fn_710122ddf0(UnkAtkPlayer_l22db9c* self, const UnkAtkSendA_l22db9c* a, const UnkAtkSendB_l22db9c* b,
                   UnkAtkSendState_l22db9c* state);

void fn_710122db9c(UnkAtkPlayer_l22db9c* self, const UnkAtkArray_l22db9c<f32>* volumes,
                   const UnkAtkSendA_l22db9c* sendA, const UnkAtkSendB_l22db9c* sendB,
                   const UnkAtkMask_l22db9c* mask) {
    if (self->voice == nullptr)
        return;

    const bool hasVolumes = fn_710120f368(self->voice);
    if (volumes != nullptr && hasVolumes) {
        const s32 channelCount = self->output->GetChannelCount();
        // The first four channels are the main outputs; the rest take the extra volumes.
        for (s32 channel = 4; channel < channelCount; channel++) {
            const f32 volume = volumes->Get(channel - 4);
            if (volume != fn_710120f340(self->voice, channel)) {
                fn_710120f378(self->voice, channel, volume);
                self->dirty |= 8;
            }
        }
    }

    const bool hasSends = fn_710120f414(self->voice);
    if (hasSends && sendA != nullptr && sendB != nullptr)
        fn_710122ddf0(self, sendA, sendB, fn_710120f39c(self->voice));

    const bool hasMask = fn_710120f478(self->voice);
    if (mask == nullptr || !hasMask)
        return;

    UnkAtkMask_l22db9c* current = fn_710120f424(self->voice);
    const u8 enabled = mask->enabled;
    if ((enabled != 0) != (current->enabled != 0)) {
        current->enabled = enabled;
        if (enabled == 0) {
            self->dirty |= 0x48;
            return;
        }
    }

    const f32 gain = !(mask->gain < 0.0f) ? mask->gain : 0.0f;
    if (gain != current->gain) {
        current->gain = gain;
        self->dirty |= 0x48;
    }

    const s32 channelCount = self->output->GetChannelCount();
    for (s32 i = 0; i < channelCount; i++) {
        const u8 on = mask->channels.Get(i);
        if (on != current->channels.Get(i)) {
            current->channels.Set(i, on);
            self->dirty |= 8;
        }
    }
}
