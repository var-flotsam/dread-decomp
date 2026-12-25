#pragma once

// CAudioComponent: functions and globals of this translation unit that other files use (tools/tu_map.py unit 1148,
// 0x7100718714-0x710071ff64). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkAudioComponent_ovb0015;
struct UnkEntitySoundComponent;
namespace base::snd { struct SoundHandle; }
void fn_7100719064(UnkEntitySoundComponent* self, bool a, bool b, bool c, bool d);
void fn_710071a524(UnkEntitySoundComponent* self, void* a, f32 x, f32 y);
void fn_7100719894(void* player, base::snd::SoundHandle handle, f32 a, f32 b);
base::snd::SoundHandle CAudioComponent_FindSoundHandleByPath(UnkEntitySoundComponent* self, void* a);
struct UnkAudioVolumes_l71a398;
// Sets the volume of the categories `mask` selects, over `time`.
void fn_710071a398(UnkAudioVolumes_l71a398* self, u32* mask, f32 volume, f32 time);
extern s32 g_unk_717270f61c;  // The live sound count.
extern void* g_unk_7101a6cca0[];
void fn_710071f634(UnkAudioComponent_ovb0015* self, const u32* groups, s32 level, f32 time);
void fn_7100719444(void* emitter, u32 flags);  // makes room for that many sound links
