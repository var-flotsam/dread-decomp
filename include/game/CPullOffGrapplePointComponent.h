#pragma once

// CPullOffGrapplePointComponent: functions and globals of this translation unit that other files use (tools/tu_map.py unit 1296,
// 0x710082d53c-0x710082f30c). One declaration per symbol: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkTUProperty.h"
#include "types.h"

struct UnkTimelineComponent;
struct WeakHandle;

extern void* g_unk_7101a77000[];  // The listener's vtable.
extern void* g_unk_7101a76dc0[];  // The class's vtable.
void* fn_710082e510(void* key);
void fn_710082efe8(UnkTimelineComponent* timeline, WeakHandle** out);
extern UnkProperty g_unk_7172724fd8;
