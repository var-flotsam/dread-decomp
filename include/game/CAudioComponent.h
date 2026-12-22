#pragma once

// CAudioComponent: functions and globals of this translation unit that other files use (tools/tu_map.py unit 1148,
// 0x7100718714-0x710071ff64). One declaration per function: include this instead of declaring one.
// Names and layouts are placeholders.
#include "types.h"

struct UnkAudioComponent_ovb0015;
struct UnkEntitySoundComponent;
namespace base::snd { struct SoundHandle; }
void fn_7100719064(UnkEntitySoundComponent* self, bool a, bool b, bool c, bool d);
void fn_710071a524(UnkEntitySoundComponent* self, void* a, f32 x, f32 y);
void fn_7100719894(void* player, base::snd::SoundHandle handle, f32 a, f32 b);
base::snd::SoundHandle CAudioComponent_FindSoundHandleByPath(UnkEntitySoundComponent* self, void* a);
void fn_710071a398(void* target, u32* mask, f32 a, f32 b);
extern s32 g_unk_717270f61c;  // The live sound count.
extern void* g_unk_7101a6cca0[];
void fn_710071f634(UnkAudioComponent_ovb0015* self, const u32* groups, s32 level, f32 time);
