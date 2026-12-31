#pragma once

// An nn::atk emitter (unit 2772): its channels, the parameters it pushes to them with their dirty flags, its state
// and its link in the emitters' list.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkAtkListLink_b0148.h"
#include "types.h"

struct UnkAtkReceiver_l22e0c4;
struct UnkAtkVoice_l22db9c;

struct UnkAtkMixTable_l22d048 {
    f32 gains[24];
};

struct UnkAtkEmitterChannel_l22d048 {
    u8 pad_0x0[0x8];
    f32 pitch;                      // 0x8
    s32 priority;                   // 0xc
    UnkAtkMixTable_l22d048 output;  // 0x10
    u8 pad_0x70[0x70];
};
static_assert(sizeof(UnkAtkEmitterChannel_l22d048) == 0xe0, "channel size");

struct UnkAtkVolumes_l22e0c4 {
    f32 field_0x0;
    f32 field_0x4;
    f32 field_0x8;
    f32 field_0xc;
    f32 field_0x10;
    f32 field_0x14;
};

struct UnkAtkMixParams_l22d048 {
    f32 field_0x0;
    u32 field_0x4;
    UnkAtkVolumes_l22e0c4 field_0x8[2];
    f32 field_0x38;
    f32 field_0x3c;
    u8 pad_0x40[0x14];
};
static_assert(sizeof(UnkAtkMixParams_l22d048) == 0x54, "mix size");

struct UnkAtkEmitter_b0147 {
    enum DirtyFlag {
        DirtyFlag_0x1 = 1 << 0,
        DirtyFlag_0x2 = 1 << 1,
        DirtyFlag_Priority = 1 << 2,
        DirtyFlag_Mix = 1 << 3,
        DirtyFlag_LowPass = 1 << 4,
        DirtyFlag_BandPass = 1 << 5,
        DirtyFlag_Pitch = 1 << 6,
    };

    UnkAtkEmitterChannel_l22d048 channels[2];
    s32 field_0x1c0;
    s32 channel_count;  // 0x1c4
    u8 pad_0x1c8[0x10];
    bool field_0x1d8;
    bool active;  // 0x1d9
    bool field_0x1da;
    bool field_0x1db;
    bool field_0x1dc;
    u8 pad_0x1dd[0xb];
    u16 dirty;  // 0x1e8
    u8 pad_0x1ea[0x2];
    f32 pitch;     // 0x1ec
    s32 priority;  // 0x1f0
    s32 field_0x1f4;
    u32 field_0x1f8;
    f32 low_pass;  // 0x1fc
    u8 pad_0x200[0xc];
    UnkAtkMixParams_l22d048 mix;  // 0x20c
    UnkAtkVoice_l22db9c* voice;   // 0x260
    u8 pad_0x268[0x10];
    u32 state;  // 0x278
    u8 pad_0x27c[0x4];
    UnkAtkReceiver_l22e0c4* field_0x280;
    UnkAtkListLink_b0148 link;  // 0x288
};
static_assert(__builtin_offsetof(UnkAtkEmitter_b0147, voice) == 0x260, "voice offset");
static_assert(__builtin_offsetof(UnkAtkEmitter_b0147, link) == 0x288, "link offset");
