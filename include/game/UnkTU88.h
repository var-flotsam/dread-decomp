#pragma once

// UnkTU88: functions and globals of this translation unit that other files use (tools/tu_map.py unit 88,
// 0x71000e98a0-0x71000ecda0). One declaration per symbol: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "reflected/base/core/CAsset.h"
#include "types.h"

struct UnkResKey;
struct UnkResRegistry;
struct UnkResPathMapView;
struct UnkResPathNode;

void fn_71000ea064(void* list);
extern char g_unk_7101a1b888[];  // the registry's vtable
// Loads the resource `key` names (null when it can't), uncounted.
base::core::CAsset* fn_71000eaf20(UnkResRegistry* self, const UnkResKey* key, u32 flag, void* a);
// The bucket head of a path map.
UnkResPathNode** fn_71000ec350(UnkResPathMapView* map, u32 bucket);
