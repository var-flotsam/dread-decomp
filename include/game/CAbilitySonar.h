#pragma once

// CAbilitySonar: functions and globals of this translation unit that other files use (tools/tu_map.py unit 434,
// 0x7100333544-0x710033a318). One declaration per symbol: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CFilePathStrId.h"
#include "base/global/CStrId.h"
#include "types.h"

struct UnkIdPathPair_7100333544;
struct UnkRenderPool;
struct UnkSwitchObject;
void* fn_7100339d48(UnkRenderPool* pool, const base::global::CFilePathStrId* path, UnkSwitchObject** out, const base::global::CStrId* name);
void fn_7100333544(UnkIdPathPair_7100333544* self);
extern void* g_unk_7101a235c0[];

// The curve the pulse grows along: its name and the number of times that was read.
struct UnkSonarCurve {
    u8 pad_0x0[0x10];
    const char* name;  // 0x10
    u8 pad_0x18[0x2c];
    u32 uses;  // 0x44
};

// The sonar's tunable values.
struct UnkSonarTunable {
    u8 pad_0x0[0x24];
    u32 field_0x24;
    f32 fade_time;   // 0x28
    f32 max_radius;  // 0x2c
    u8 pad_0x30[0x30];
    u32 field_0x60;
    u8 pad_0x64[0x14];
    f32 grow_time;  // 0x78
    u8 pad_0x7c[4];
    UnkSonarCurve* curve;  // 0x80
};
extern UnkSonarTunable g_tunable_ability_sonar;
