#pragma once

// operator_new: functions of this translation unit that other files call (tools/tu_map.py unit 60,
// 0x7100082c38-0x7100084240). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkSoundVoice2_b56;
struct UnkVoicePool_b56;
u64 BlockFreeList_IndexOf(UnkVoicePool_b56* self, UnkSoundVoice2_b56* voice);
void fn_71000839c0(bool current_thread);
void fn_7100083a10();
void* BlockFreeList_Pop(UnkVoicePool_b56* self);
void BlockFreeList_Push(UnkVoicePool_b56* self, UnkSoundVoice2_b56* voice);
