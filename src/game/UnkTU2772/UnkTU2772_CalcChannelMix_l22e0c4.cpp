// nn::atk unit 2772: works out one channel's gains for an output device: its six speaker volumes, given as such
// or taken from its pan and surround pan, folded down for the device's output mode and laid out over the
// receiver's buses (a voice may bring its own value).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkAtkEmitter.h"
#include "game/UnkTU2772.h"
#include "game/UnkTU99.h"
#include "types.h"

struct UnkAtkReceiver_l22e0c4 {
    virtual void vf_0x0();
    virtual s32 GetChannelCount();
    virtual s32 GetBusCount();
};

enum UnkAtkOutputMode_l22e0c4 : u32 {
    UnkAtkOutputMode_Monaural_l22e0c4,
    UnkAtkOutputMode_Stereo_l22e0c4,
    UnkAtkOutputMode_Surround_l22e0c4,
};

struct UnkAtkSystemMix_l22e0c4 {
    u8 pad_0x0[0xe0];
    u32 output_modes[1];   // 0xe0
    u32 downmix_modes[1];  // 0xe4
    u8 pad_0xe8[0xa65 - 0xe8];
    bool front_bypass;  // 0xa65
};

struct UnkAtkPanInfo_l22e0c4 {
    UnkAtkPanInfo_l22e0c4()
        : curve(0), center_zero_db(false), zero_db_clamp(false), field_0x6(false), front_bypass(false) {}

    u32 curve;            // square root, sine and cosine or linear
    bool center_zero_db;  // 0x4
    bool zero_db_clamp;   // 0x5
    bool field_0x6;
    bool front_bypass;  // 0x7
};

f32 fn_710122b164(const UnkAtkPanInfo_l22e0c4* info, u32 mode, f32 pan);
f32 fn_710122b204(const UnkAtkPanInfo_l22e0c4* info, f32 surround_pan);
bool fn_710120f3d4(UnkAtkVoice_l22db9c* voice);
bool fn_710120f3f0(UnkAtkVoice_l22db9c* voice, s32 bus);
f32 fn_710120f3ac(UnkAtkVoice_l22db9c* voice, s32 channel, s32 index);

static inline UnkAtkSystemMix_l22e0c4* System() {
    return static_cast<UnkAtkSystemMix_l22e0c4*>(fn_71001039f8());
}

static inline s32 SideOf(const UnkAtkEmitter_b0147* self, s32 channel) {
    if (self->channel_count == 2 && channel == 0)
        return 1;
    if (channel == 1 && self->channel_count == 2 && self->field_0x1c0 != 1)
        return 2;
    return self->field_0x1c0;
}

static inline void ShiftPan(const UnkAtkEmitter_b0147* self, f32* pan, s32 channel) {
    const s32 side = SideOf(self, channel);
    if (side == 2)
        *pan += 1.0f;
    else if (side == 1)
        *pan -= 1.0f;
}

static inline void PanForMono(const UnkAtkPanInfo_l22e0c4& info, f32* left, f32* right) {
    *left = *right = fn_710122b164(&info, UnkAtkOutputMode_Monaural_l22e0c4, 0.0f);
}

static inline void PanForStereo(const UnkAtkEmitter_b0147* self, const UnkAtkPanInfo_l22e0c4& info,
                                const UnkAtkMixParams_l22d048* params, u32 mode, s32 channel, f32* left, f32* right) {
    if (self->channel_count >= 2 && self->field_0x1f4 == 1) {
        switch (channel) {
        case 0:
            *left = fn_710122b164(&info, mode, params->field_0x38);
            break;
        case 1:
            *right = fn_710122b164(&info, mode, 0.0f - params->field_0x38);
            break;
        }
    } else if (self->field_0x1c0 != 0 && self->field_0x1f4 != 0 && !System()->front_bypass) {
        if (self->field_0x1c0 == 1)
            *left = fn_710122b164(&info, mode, params->field_0x38);
        else
            *right = fn_710122b164(&info, mode, 0.0f - params->field_0x38);
    } else {
        f32 pan = params->field_0x38;
        ShiftPan(self, &pan, channel);
        *left = fn_710122b164(&info, mode, pan);
        *right = fn_710122b164(&info, mode, 0.0f - pan);
    }
}

static inline void SurroundForMono(const UnkAtkPanInfo_l22e0c4& info, f32* front, f32* rear) {
    *front = fn_710122b204(&info, 0.0f);
    *rear = fn_710122b204(&info, 2.0f);
}

static inline void SurroundForSurround(const UnkAtkPanInfo_l22e0c4& info, const UnkAtkMixParams_l22d048* params,
                                       f32* front, f32* rear) {
    *front = fn_710122b204(&info, params->field_0x3c);
    *rear = fn_710122b204(&info, 2.0f - params->field_0x3c);
}

void fn_710122e0c4(UnkAtkEmitter_b0147* self, UnkAtkMixTable_l22d048* out, const UnkAtkMixParams_l22d048* params,
                   UnkAtkVoice_l22db9c* voice, s32 channel, u32 output) {
    const u32 mode = System()->output_modes[output];
    const bool front_bypass = System()->front_bypass;
    s32 bus;
    UnkAtkVolumes_l22e0c4 volumes;
    if (!params->field_0x4) {
        UnkAtkPanInfo_l22e0c4 info;
        if (front_bypass)
            info.front_bypass = true;
        switch (self->field_0x1f8) {
        case 0:
            info.curve = 0;
            break;
        case 1:
            info.curve = 0;
            info.center_zero_db = true;
            break;
        case 2:
            info.curve = 0;
            info.center_zero_db = true;
            info.zero_db_clamp = true;
            break;
        case 3:
            info.curve = 1;
            break;
        case 4:
            info.curve = 1;
            info.center_zero_db = true;
            break;
        case 5:
            info.curve = 1;
            info.center_zero_db = true;
            info.zero_db_clamp = true;
            break;
        case 6:
            info.curve = 2;
            break;
        case 7:
            info.curve = 2;
            info.center_zero_db = true;
            break;
        case 8:
            info.curve = 2;
            info.center_zero_db = true;
            info.zero_db_clamp = true;
            break;
        default:
            info.curve = 0;
            break;
        }

        f32 left = 0.0f;
        f32 right = 0.0f;
        f32 front = 0.0f;
        f32 rear = 0.0f;
        switch (mode) {
        case UnkAtkOutputMode_Monaural_l22e0c4:
            PanForMono(info, &left, &right);
            break;
        case UnkAtkOutputMode_Stereo_l22e0c4:
        case UnkAtkOutputMode_Surround_l22e0c4:
            PanForStereo(self, info, params, mode, channel, &left, &right);
            break;
        }
        switch (mode) {
        case UnkAtkOutputMode_Monaural_l22e0c4:
        case UnkAtkOutputMode_Stereo_l22e0c4:
            SurroundForMono(info, &front, &rear);
            break;
        case UnkAtkOutputMode_Surround_l22e0c4:
            SurroundForSurround(info, params, &front, &rear);
            break;
        }

        volumes.field_0x0 = left * front;
        volumes.field_0x4 = right * front;
        volumes.field_0x8 = left * rear;
        volumes.field_0xc = right * rear;
        volumes.field_0x10 = 0.0f;
        volumes.field_0x14 = 0.0f;
    } else {
        volumes = params->field_0x8[channel];
    }

    switch (System()->downmix_modes[output]) {
    case 0:
        switch (mode) {
        case UnkAtkOutputMode_Stereo_l22e0c4:
            volumes.field_0x0 = volumes.field_0x4 = (volumes.field_0x4 + volumes.field_0x0) * 0.5f;
            break;
        case UnkAtkOutputMode_Surround_l22e0c4:
            volumes.field_0x0 += volumes.field_0x8;
            volumes.field_0x4 += volumes.field_0xc;
            volumes.field_0x8 = 0.0f;
            volumes.field_0xc = 0.0f;
            volumes.field_0x0 = volumes.field_0x4 = (volumes.field_0x4 + volumes.field_0x0) * 0.5f;
            break;
        }
        break;
    case 1:
        if (mode == UnkAtkOutputMode_Surround_l22e0c4) {
            volumes.field_0x4 = volumes.field_0xc + volumes.field_0x4;
            volumes.field_0xc = 0.0f;
            volumes.field_0x0 = volumes.field_0x8 + volumes.field_0x0;
            volumes.field_0x8 = 0.0f;
        }
        break;
    }

    for (s32 i = 0; i < 24; ++i) {
        bus = i / self->field_0x280->GetChannelCount();
        if (bus >= self->field_0x280->GetBusCount()) {
            out->gains[i] = 0.0f;
        } else if (voice != nullptr && fn_710120f414(voice) && fn_710120f3d4(voice) && fn_710120f3f0(voice, bus)) {
            out->gains[i] = fn_710120f3ac(voice, channel, i);
        } else {
            switch (i % self->field_0x280->GetChannelCount()) {
            case 0:
                out->gains[i] = volumes.field_0x0;
                break;
            case 1:
                out->gains[i] = volumes.field_0x4;
                break;
            case 2:
                out->gains[i] = volumes.field_0x8;
                break;
            case 3:
                out->gains[i] = volumes.field_0xc;
                break;
            case 4:
                out->gains[i] = volumes.field_0x10;
                break;
            case 5:
                out->gains[i] = volumes.field_0x14;
                break;
            default:
                out->gains[i] = 0.0f;
                break;
            }
        }
    }
}
