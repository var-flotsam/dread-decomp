#pragma once

// UnkTU99: functions and globals of this translation unit that other files use (tools/tu_map.py unit 99,
// 0x71000f43c0-0x71001043e4). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/snd/UnkSoundSystemATK.h"
#include "base/UnkDefaultAllocator.h"
#include "types.h"

struct UnkSoundStart;
struct UnkInterp_7100105f94;
struct UnkListener_7100105f94;
struct UnkAtkHeap;
struct UnkIdMap;
struct UnkTunable;
struct UnkTunableTokens;
struct UnkRampTable;  // the sound system's per-channel ramps (unit 99)
void fn_71000fbe1c(UnkRampTable* self, s32 channel, f32 value, f32 duration);
void fn_71000fc570(const char* text, const char* separator, UnkTunableTokens* out);
void fn_71000fc7cc(UnkTunableTokens* self);
extern UnkTunable g_tunable_sound_system_atk;  // base::snd::CSoundSystemATK's tunable.
extern UnkIdMap* g_unk_7101d685c8;
extern UnkAtkHeap g_unk_7108b69038;
void* fn_71001039f8();
void fn_71000ffd4c(UnkListener_7100105f94* listener, UnkInterp_7100105f94* block, s32 value);
extern u8 g_unk_7108b6adb0[] __attribute__((visibility("hidden")));
extern u8 g_unk_7108b6ae38[] __attribute__((visibility("hidden")));
extern u8 g_unk_7108b6af50[] __attribute__((visibility("hidden")));
extern u8 g_unk_7108b6afe8[] __attribute__((visibility("hidden")));
// The payload size of each command of the sound system's second queue, by command number.
extern const s32 g_unk_7101647aa8[] __attribute__((visibility("hidden")));
extern UnkAtkHeap g_unk_7108b690a8;
void fn_71000fd1d4(void* member, f32 fade, const u32* mask);
void fn_71000fea74(void* member, u32 mask, f32 fade);
// Defined in this unit and called from other units' files (placeholder name).
void fn_71000fbce0(base::snd::UnkSoundSystemATK* self, bool on, const s32* mask);
void fn_71000f4414(void* sound);
bool fn_71000f4ebc(UnkSoundStart* self, u32 id, u32 c, f32 a, f32 b);
bool fn_71000fdfd8(base::snd::UnkSoundSystemATK* self, const base::global::CFilePathStrId& path, f32 value);
bool fn_7100100804(base::snd::UnkSoundSystemATK* self, const base::global::CFilePathStrId& path);
extern u8 g_unk_7108b6b3c0[] __attribute__((visibility("hidden")));
extern u8 g_unk_7108b6b600[] __attribute__((visibility("hidden")));
// The sub-allocator for the engine's work buffers and the two engine heaps.
extern base::UnkSubAllocator g_unk_7108b69000;
// The unit's static data: the sound archive player's block and what follows it.
extern u8 g_unk_7108b6abc8[0xa68] __attribute__((visibility("hidden")));
// The sound archive (nn::atk, set up by the unit's static initialiser).
extern u8 g_unk_7108b6bd10[] __attribute__((visibility("hidden")));
// The sound archive player's parts.
struct UnkArchivePlayer {
    u8 manager[0x6f0];
    u8 data_manager[0x240];
    u8 player[0x30];
};
extern UnkArchivePlayer g_unk_7108b6acd0 __attribute__((visibility("hidden")));
