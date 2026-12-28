#pragma once

// CSoundManager: functions and globals of this translation unit that other files use (tools/tu_map.py unit 2646,
// 0x710101facc-0x710102cba4). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkStrIdPathPair.h"
#include "base/global/CRntVector.h"
#include "base/snd/SoundHandle.h"
#include "types.h"

struct UnkTable_0x28_01025a9c;
struct UnkSoundOwned_b0038;
// An audio preset, as the sound manager reads it.
struct UnkAudioPreset_b0038 {
    u8 pad_0x0[0x58];
    u64 key;  // 0x58
    u8 pad_0x60[0x578 - 0x60];
    s32 max_sounds;  // 0x578
    f32 min_volume;  // 0x57c
    u8 pad_0x580[0x5a8 - 0x580];
    f32 field_0x5a8;
};
static_assert(__builtin_offsetof(UnkAudioPreset_b0038, field_0x5a8) == 0x5a8, "UnkAudioPreset_b0038 layout");
namespace base::snd { struct SoundHandle; }
struct UnkDropPlayer_ovb0208;
struct UnkDropTarget;
struct UnkEntityWithSound;
base::snd::SoundHandle fn_7101024b28(UnkDropTarget* self, void* record, void* source, void* a, u32 b);
base::snd::SoundHandle fn_71010247e4(UnkDropTarget* self, void* ids, UnkEntityWithSound* entity, const f32* position, void* scales, u32 b);
base::snd::SoundHandle fn_7101023f04(UnkDropTarget* target, void* entry, UnkDropPlayer_ovb0208* player, void* arg4, u32 arg5);
extern void* g_unk_7101cac5d8[];
extern void* g_unk_7101cac688[];
extern void* g_unk_7101cac6e8[];
base::snd::SoundHandle CSoundManager_PlayPresetFromIdPath(UnkDropTarget* self, const UnkStrIdPathPair* ids, void* a, u32 b);
void fn_710102be04(base::global::CRntVector<u64>* array);
bool fn_710102423c(UnkDropTarget* self, UnkAudioPreset_b0038* preset);
void fn_71010244a8(UnkDropTarget* self, base::snd::SoundHandle handle);
void fn_710102796c(UnkSoundOwned_b0038* owned);
void fn_71010287d4(UnkTable_0x28_01025a9c* self);
