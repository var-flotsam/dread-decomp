#pragma once

// CDeviceNX: functions and globals of this translation unit that other files use (tools/tu_map.py unit 38,
// 0x710002da00-0x710002f4e4). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntString.h"
#include "types.h"
s32 fn_710002eec8(void* table, void* path, void* data, u64 size, bool commit, bool create);
extern void* g_unk_7101a1a070[];  // Base part's vtable (fn_71000732d4).
u32 fn_710002ed98(void* table, base::global::CRntString* path, void* a, u32 b, void* c, u32 d, u32 e);
u32 fn_710002ec40(void* table, base::global::CRntString* path);
base::global::CRntString fn_710002df80(void* table, base::global::CRntString path);
u32 fn_710002e168(void* table, base::global::CRntString* path);
// Deletes a directory, with `delete_files` after the files listed in it (committing the save data after each if asked).
// 0, or 0x7fffffff when it could not.
s32 fn_710002e224(void* table, void* entry, bool delete_files, bool commit);
