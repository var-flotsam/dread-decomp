#pragma once

// UnkTU228: functions of this translation unit that other files call (tools/tu_map.py unit 228,
// 0x710019fe7c-0x71001a12f4). One declaration per function: include this instead of declaring one.
// Inferred names, layouts and comments are unchecked unless marked.
#include "base/global/CFilePathStrId.h"
#include "types.h"

struct UnkDecalResource;
struct UnkDecalResourceMgr;
void fn_71001a080c(UnkDecalResourceMgr* mgr, UnkDecalResource* resource);
UnkDecalResource* fn_710019ffe8(UnkDecalResourceMgr* mgr, const base::global::CFilePathStrId* path, bool flag);
