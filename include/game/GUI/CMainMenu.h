#pragma once

// CMainMenu: functions and globals of this translation unit that other files use (tools/tu_map.py unit 1687,
// 0x7100b3422c-0x7100b3699c). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/CClass.h"
#include "base/global/CStrId.h"
#include "types.h"

struct UnkMenuTarget;
void fn_7100b364dc(UnkMenuTarget* target);
extern char g_unk_7101a9c360[];  // The listeners' vtable.
void fn_7100b35704(base::reflection::ReflectedObject*, u32, bool);
extern base::global::CStrId g_unk_7172763718 __attribute__((visibility("hidden")));
extern char g_unk_7101a9c0f0[];
