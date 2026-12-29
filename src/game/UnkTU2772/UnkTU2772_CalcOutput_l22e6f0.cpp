// build-flags: debug-info
// nn::atk unit 2772: works out an emitter's output gains for one device: every bus's send level (the first four
// from the emitter, the rest from the voice) times the volume times the channel's own gain. The levels stay zero
// when none of the emitter's output lines feeds the device.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <algorithm>

#include "game/UnkTU99.h"
#include "types.h"

struct UnkAtkVoice_l22db9c;

struct UnkAtkMixTable_l22d048 {
    f32 gains[24];
};

struct UnkAtkMixParams_l22e6f0 {
    f32 volume;
    u8 pad_0x4[0x3c];
    f32 sends[4];  // 0x40, the main bus's counted from one
    u8 pad_0x50[0x4];
};

struct UnkAtkReceiver_l22e6f0 {
    virtual void vf_0x0();
    virtual s32 GetChannelCount();
    virtual s32 GetBusCount();
    virtual void vf_0x18();
    virtual bool IsLevelClamped(s32 bus);
};

struct UnkAtkEmitter_l22e6f0 {
    u8 pad_0x0[0x208];
    u32 output_lines;  // 0x208, one bit per line
    u8 pad_0x20c[0x74];
    UnkAtkReceiver_l22e6f0* receiver;  // 0x280
};

struct UnkAtkSystemLines_l22e6f0 {
    u8 pad_0x0[0x510];
    u8 line_devices[32];  // 0x510, the devices each output line feeds, one bit per device
};

bool fn_710120f368(UnkAtkVoice_l22db9c* voice);
f32 fn_710120f340(UnkAtkVoice_l22db9c* voice, s32 channel);
bool fn_710120f488(UnkAtkVoice_l22db9c* voice);
bool fn_710120f450(UnkAtkVoice_l22db9c* voice, s32 bus);
f32 fn_710120f434(UnkAtkVoice_l22db9c* voice);

static inline f32 Clamp(f32 value, f32 min, f32 max) {
    return value > max ? max : (value < min ? min : value);
}

void fn_710122e6f0(UnkAtkEmitter_l22e6f0* self, UnkAtkMixTable_l22d048* out, s32 device,
                   const UnkAtkMixParams_l22e6f0* params, UnkAtkVoice_l22db9c* voice,
                   const UnkAtkMixTable_l22d048* channel_gains) {
    const s32 bus_count = self->receiver->GetBusCount();
    f32 levels[24];
    for (s32 bus = 0; bus < bus_count; ++bus)
        levels[bus] = 0.0f;

    u32 devices = 0;
    for (s32 line = 0; line < 32; ++line) {
        if (self->output_lines & (1 << line))
            devices |= static_cast<UnkAtkSystemLines_l22e6f0*>(fn_71001039f8())->line_devices[line];
    }

    if (devices & (1 << device)) {
        for (s32 bus = 0; bus < bus_count; ++bus) {
            if (bus < 4) {
                f32 send = params->sends[bus];
                if (bus == 0)
                    send += 1.0f;
                if (self->receiver->IsLevelClamped(bus))
                    levels[bus] = Clamp(send, 0.0f, 1.0f);
                else
                    levels[bus] = std::max(send, 0.0f);
            } else {
                if (voice == nullptr || !fn_710120f368(voice))
                    break;
                if (self->receiver->IsLevelClamped(bus))
                    levels[bus] = Clamp(fn_710120f340(voice, bus), 0.0f, 1.0f);
                else
                    levels[bus] = std::max(fn_710120f340(voice, bus), 0.0f);
            }
        }
    }

    for (s32 bus = 0; bus < bus_count; ++bus) {
        for (s32 channel = 0; channel < std::min(self->receiver->GetChannelCount(), 6); ++channel) {
            const s32 index = bus * self->receiver->GetChannelCount() + channel;
            f32 gain = params->volume * levels[bus] * channel_gains->gains[index];
            if (voice != nullptr && fn_710120f488(voice) && !fn_710120f450(voice, bus))
                gain *= fn_710120f434(voice);
            out->gains[index] = gain;
        }
    }
}
