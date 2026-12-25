#pragma once

// UnkTU259: the two timed screen effects' state and the parameters the renderer reads, shared by the
// unit's files.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "types.h"

// How the first effect runs (0x1c bytes).
struct UnkEffectDesc_l1d90f8 {
    f32 duration = 0.3f;
    f32 field_0x4 = 0.1f;
    f32 field_0x8 = 6.9f;
    f32 field_0xc = 0.875f;
    f32 field_0x10 = 0.14f;
    f32 field_0x14 = 0.015f;
    f32 field_0x18 = 0.0f;
};

// A string id made on first use, with its guard. The unit's statics are one block, merged by the compiler, so
// the guard is spelled out here.
struct UnkLazyId_716e595f88 {
    base::global::StrIdBase id;
    u64 guard;
};

// The two effects' state, with the unit's string ids between its fields.
struct UnkEffectTimers {
    bool first_active;
    u8 second_active;
    u8 pad_0x2[0x6];
    f32 first_time;   // 0x8, counts down
    f32 second_time;  // 0xc, counts down
    u8 pad_0x10[0x18];
    base::global::CStrId name;       // 0x28: of the last pass
    UnkLazyId_716e595f88 screen_size;  // 0x30
    UnkLazyId_716e595f88 max_size;     // 0x40
    UnkEffectDesc_l1d90f8 desc;  // 0x50, of the first effect
};
static_assert(__builtin_offsetof(UnkEffectTimers, desc) == 0x50, "UnkEffectTimers layout");

// The effects' switches and the parameters the last pass reads (UnkEffectState, below, from 0x10 on).
struct UnkEffectSettings {
    bool field_0x0;
    u8 pad_0x1[0x3];
    bool field_0x4;
    u8 pad_0x5[0x3];
    bool field_0x8;
    u8 pad_0x9[0x3];
    bool field_0xc;
    u8 pad_0xd[0x7];
    f32 field_0x14;
    f32 field_0x18;
    f32 field_0x1c;
    f32 field_0x20;
    f32 field_0x24;
    f32 field_0x28;
    f32 field_0x2c;
    f32 field_0x30;
    f32 field_0x34;
    u8 pad_0x38[0x4];
    f32 field_0x3c;
    f32 field_0x40;
    f32 field_0x44;
    f32 field_0x48;
    f32 field_0x4c;
    f32 field_0x50;
    f32 field_0x54;
    f32 field_0x58;
    f32 field_0x5c;
    f32 field_0x60;
    f32 field_0x64;
    f32 field_0x68;
    f32 field_0x6c;
};
static_assert(__builtin_offsetof(UnkEffectSettings, field_0x6c) == 0x6c, "layout");

// The effect parameters the renderer reads (0x5c bytes), and their defaults.
struct UnkEffectParams {
    u8 pad_0x0[0x28];
    f32 field_0x28;
    f32 field_0x2c;
    f32 field_0x30;
    f32 field_0x34;
    f32 field_0x38;
    f32 field_0x3c;
    u8 pad_0x40[0x4];
    f32 field_0x44;
    f32 field_0x48;
    f32 field_0x4c;
    u8 pad_0x50[0xc];
};
static_assert(sizeof(UnkEffectParams) == 0x5c, "UnkEffectParams layout");

// The parameters, after a scale the second effect reads.
struct UnkEffectState {
    f32 scale;
    UnkEffectParams params;  // 0x4
};

extern __attribute__((visibility("hidden"))) UnkEffectTimers g_unk_716e595f88;
extern __attribute__((visibility("hidden"))) UnkEffectSettings g_unk_7101a1e83c;
extern __attribute__((visibility("hidden"))) UnkEffectState g_unk_7101a1e84c;
