// nn::atk unit 2772: works out one channel's gains for an output device: its six speaker volumes, given as such
// or taken from its pan and surround pan, folded down for the device's output mode and laid out over the
// receiver's buses (a voice may bring its own value).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkTU2772.h"
#include "game/UnkTU99.h"
#include "types.h"

struct UnkAtkVoice_l22db9c;

struct UnkAtkMixTable_l22d048 {
    f32 gains[24];
};

struct UnkAtkSpeakerVolumes_l22e0c4 {
    f32 front_left;
    f32 front_right;
    f32 rear_left;
    f32 rear_right;
    f32 center;
    f32 low;

    f32 Get(s32 speaker) const {
        switch (speaker) {
        case 0:
            return front_left;
        case 1:
            return front_right;
        case 2:
            return rear_left;
        case 3:
            return rear_right;
        case 4:
            return center;
        case 5:
            return low;
        default:
            return 0.0f;
        }
    }
};

struct UnkAtkMixParams_l22d048 {
    f32 volume;
    u32 uses_volumes;                         // 0x4
    UnkAtkSpeakerVolumes_l22e0c4 volumes[2];  // 0x8
    f32 pan;                                  // 0x38
    f32 surround_pan;                         // 0x3c
    f32 sends[4];                             // 0x40
    u8 pad_0x50[0x4];
};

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

struct UnkAtkEmitter_b0147 {
    u8 pad_0x0[0x1c0];
    s32 side;           // 0x1c0, 1 for the left one of a pair, 2 for the right one
    s32 channel_count;  // 0x1c4
    u8 pad_0x1c8[0x2c];
    s32 pan_mode;   // 0x1f4
    u32 pan_curve;  // 0x1f8
    u8 pad_0x1fc[0x84];
    UnkAtkReceiver_l22e0c4* receiver;  // 0x280

    // Moves the pan of one channel of a pair to its own side.
    void ShiftPan(f32* pan, s32 channel) const {
        const bool is_left = channel == 0 && channel_count == 2;
        const bool is_right = channel == 1 && channel_count == 2;
        if (is_left || side == 1)
            *pan -= 1.0f;
        else if (is_right || side == 2)
            *pan += 1.0f;
    }
};

struct UnkAtkSystemMix_l22e0c4 {
    u8 pad_0x0[0xe0];
    u32 output_modes[1];   // 0xe0
    u32 downmix_modes[1];  // 0xe4
    u8 pad_0xe8[0xa65 - 0xe8];
    bool front_bypass;  // 0xa65
};

// How a pan becomes a gain.
struct UnkAtkPanInfo_l22e0c4 {
    UnkAtkPanInfo_l22e0c4() : curve(0), center_zero_db(false), zero_db_clamp(false), field_0x6(false), front_bypass(false) {}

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

void fn_710122e0c4(UnkAtkEmitter_b0147* self, UnkAtkMixTable_l22d048* out, const UnkAtkMixParams_l22d048* params,
                   UnkAtkVoice_l22db9c* voice, s32 channel, u32 output) {
    const u32 mode = System()->output_modes[output];
    const bool front_bypass = System()->front_bypass;
    UnkAtkSpeakerVolumes_l22e0c4 volumes;
    if (params->uses_volumes) {
        volumes = params->volumes[channel];
    } else {
        UnkAtkPanInfo_l22e0c4 info;
        if (front_bypass)
            info.front_bypass = true;
        switch (self->pan_curve) {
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
            left = right = fn_710122b164(&info, mode, 0.0f);
            break;
        case UnkAtkOutputMode_Stereo_l22e0c4:
        case UnkAtkOutputMode_Surround_l22e0c4:
            if (self->channel_count >= 2 && self->pan_mode == 1) {
                switch (channel) {
                case 0:
                    left = fn_710122b164(&info, mode, params->pan);
                    break;
                case 1:
                    right = fn_710122b164(&info, mode, 0.0f - params->pan);
                    break;
                }
            } else if (self->side != 0 && self->pan_mode != 0 && !System()->front_bypass) {
                if (self->side == 1)
                    left = fn_710122b164(&info, mode, params->pan);
                else
                    right = fn_710122b164(&info, mode, 0.0f - params->pan);
            } else {
                f32 pan = params->pan;
                self->ShiftPan(&pan, channel);
                left = fn_710122b164(&info, mode, pan);
                right = fn_710122b164(&info, mode, 0.0f - pan);
            }
            break;
        }

        if (mode == UnkAtkOutputMode_Surround_l22e0c4) {
            front = fn_710122b204(&info, params->surround_pan);
            rear = fn_710122b204(&info, 2.0f - params->surround_pan);
        } else if (mode == UnkAtkOutputMode_Monaural_l22e0c4 || mode == UnkAtkOutputMode_Stereo_l22e0c4) {
            front = fn_710122b204(&info, 0.0f);
            rear = fn_710122b204(&info, 2.0f);
        }

        volumes.front_left = left * front;
        volumes.front_right = right * front;
        volumes.rear_left = left * rear;
        volumes.rear_right = right * rear;
        volumes.center = 0.0f;
        volumes.low = 0.0f;
    }

    switch (System()->downmix_modes[output]) {
    case 0:
        if (mode == UnkAtkOutputMode_Surround_l22e0c4) {
            const f32 sum = (volumes.rear_right + volumes.front_right) + (volumes.rear_left + volumes.front_left);
            volumes.rear_right = 0.0f;
            volumes.rear_left = 0.0f;
            volumes.front_left = volumes.front_right = sum * 0.5f;
        } else if (mode == UnkAtkOutputMode_Stereo_l22e0c4) {
            volumes.front_left = volumes.front_right = (volumes.front_right + volumes.front_left) * 0.5f;
        }
        break;
    case 1:
        if (mode == UnkAtkOutputMode_Surround_l22e0c4) {
            volumes.front_right = volumes.rear_right + volumes.front_right;
            volumes.rear_right = 0.0f;
            volumes.front_left = volumes.rear_left + volumes.front_left;
            volumes.rear_left = 0.0f;
        }
        break;
    }

    for (s32 i = 0; i < 24; ++i) {
        const s32 bus = i / self->receiver->GetChannelCount();
        f32 gain = 0.0f;
        if (bus < self->receiver->GetBusCount()) {
            if (voice != nullptr && fn_710120f414(voice) && fn_710120f3d4(voice) && fn_710120f3f0(voice, bus))
                gain = fn_710120f3ac(voice, channel, i);
            else
                gain = volumes.Get(i % self->receiver->GetChannelCount());
        }
        out->gains[i] = gain;
    }
}
