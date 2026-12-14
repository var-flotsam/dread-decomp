#pragma once

// CDynamicSmartLinkGroup: functions and globals of this translation unit that other files use (tools/tu_map.py unit 351,
// 0x71002647bc-0x71002696e0). One declaration per symbol: include this instead of declaring one.
// Names and layouts are placeholders.
#include "base/reflection/CClass.h"
#include "types.h"
// Re-points a collection iterator's cached value at its (index, element), kept out of line by the iterators'
// constructors and assignments. The iterators' layouts differ by collection, so it takes the iterator untyped.
void fn_7100266c44(void* iter);
extern void* g_unk_7101a20cc0[];  // The object's vtable.
extern const base::reflection::CType g_unk_71726a2bf8 __attribute__((visibility("hidden")));
