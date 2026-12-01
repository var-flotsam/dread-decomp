#pragma once

// UnkTU67: functions of this translation unit that other files call (tools/tu_map.py unit 67,
// 0x710008b6d4-0x710008c7d4). One declaration per symbol: include this instead of declaring one.
// Names and layouts are placeholders.
#include "base/UnkDestructors.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntVector.h"
#include "types.h"

struct UnkFilePathList;
struct UnkFilePathList_71000839a0;
// Lists the files under `path` into `out`.
bool fn_710008c3bc(void* base_object, const base::global::CFilePathStrId& path, UnkFilePathList_71000839a0* out);
u32* fn_710008c504(base::global::CRntVector<u32>* self, u32 index);  // The set's index array element accessor, out of line.
// The file-path id at `index` of `list`, growing the list to fit (src/game/UnkTU67/UnkTU67_EnsureSlot_l08c174.cpp).
base::UnkStrIdMemberOf<g_file_path_pool>* fn_710008c174(base::global::CRntVector<base::UnkStrIdMemberOf<g_file_path_pool>>* list,
                                                        u32 index);
