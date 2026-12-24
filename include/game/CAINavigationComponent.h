#pragma once

// CAINavigationComponent: functions and globals of this translation unit that other files use (tools/tu_map.py unit 1113,
// 0x71006f3e9c-0x71006f57e0). One declaration per symbol: include this instead of declaring one.
// Inferred names, layouts and comments are unchecked unless marked.
#include "types.h"

struct UnkWeakTarget;
struct WeakHandle;

extern void* g_unk_7101a6b780[];  // The second callback's vtable.
void fn_71006f552c(void* source, WeakHandle** slot);
UnkWeakTarget* fn_71006f4a30(void* owner);
