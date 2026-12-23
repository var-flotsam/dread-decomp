#pragma once

// CDeviceNX: functions and globals of this translation unit that other files use (tools/tu_map.py unit 38,
// 0x710002da00-0x710002f4e4). One declaration per function: include this instead of declaring one.
// Names and layouts are placeholders.
#include "base/global/CRntString.h"
#include "types.h"
s32 fn_710002eec8(void* table, void* path, void* data, u64 size, bool commit, bool create);
extern void* g_unk_7101a1a070[];  // Base part's vtable (fn_71000732d4).
u32 fn_710002ed98(void* table, base::global::CRntString* path, void* a, u32 b, void* c, u32 d, u32 e);
u32 fn_710002ec40(void* table, base::global::CRntString* path);
base::global::CRntString fn_710002df80(void* table, base::global::CRntString path);
u32 fn_710002e168(void* table, base::global::CRntString* path);
