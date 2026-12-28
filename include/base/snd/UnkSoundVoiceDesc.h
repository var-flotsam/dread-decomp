#pragma once

// What a voice of the sound system's first list is started from (fn_71000fc98c, fn_71000fce40, both in
// src/base/snd/CSoundSystemATK.cpp).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CFilePathStrId.h"
#include "base/global/CStrId.h"
#include "types.h"

struct UnkSoundVoiceDesc {
    s32 voice_group;  // +0x0, the group whose fades and pauses it follows; INT_MAX: `group`
    u32 key;          // +0x4
    s32 group;        // +0x8
    s32 channel;      // +0xc
    s32 fade_level;   // +0x10
    u8 pad_0x14[0x4];
    base::global::CStrId name;          // +0x18
    base::global::CFilePathStrId path;  // +0x20
    u32 field_0x28;
    u32 field_0x2c;
    u32 field_0x30;
    u8 pad_0x34[0x4];
    f32 volume;  // +0x38
    f32 field_0x3c;
    f32 field_0x40;
    f32 field_0x44;
    f32 field_0x48;
    f32 fade_time;  // +0x4c
    u8 pad_0x50[0x4];
    f32 priority;   // +0x54
    f32 countdown;  // +0x58
    u8 pad_0x5c[0x10];
    u8 field_0x6c;
    u8 field_0x6d;

    // The group it follows.
    s32 Group() const { return voice_group == 0x7fffffff ? group : voice_group; }
};
static_assert(__builtin_offsetof(UnkSoundVoiceDesc, field_0x6d) == 0x6d, "UnkSoundVoiceDesc placeholder layout");
