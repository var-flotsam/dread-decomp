#pragma once

// CShockWaveComponent: functions and globals of this translation unit that other files use (tools/tu_map.py unit 1505,
// 0x71009f35b0-0x71009f5730). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

namespace base::reflection {
struct ReflectedObject;
}
struct UnkActor;
struct UnkShockWaveDesc_l4697e8;
struct UnkShockWaveMember;
void fn_71009f35b0(UnkShockWaveDesc_l4697e8* self);
UnkShockWaveMember* fn_71009f3bf8(UnkShockWaveMember* self, const UnkShockWaveMember* other);  // Assignment.
extern void* g_unk_7101a8a820[];  // The component's vtable.
// Spawns a shock wave from its description; the spawned object, or null.
base::reflection::ReflectedObject* fn_71009f51f8(UnkShockWaveDesc_l4697e8* desc, UnkActor* owner);
