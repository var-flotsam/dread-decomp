#pragma once

// UnkTU67: functions of this translation unit that other files call (tools/tu_map.py unit 67,
// 0x710008b6d4-0x710008c7d4). One declaration per symbol: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkDestructors.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntVector.h"
#include "types.h"

struct UnkFilePathList;
// Lists the files under `path` into `out`.
bool fn_710008c3bc(void* base_object, const base::global::CFilePathStrId& path, UnkFilePathList* out);
u32* fn_710008c504(base::global::CRntVector<u32>* self, u32 index);  // The set's index array element accessor, out of line.
// The file-path id at `index` of `list`, growing the list to fit (src/game/UnkTU67/UnkTU67_EnsureSlot_l08c174.cpp).
using UnkPathIdMember = base::UnkStrIdMemberOf<g_file_path_pool>;  // a file-path id
UnkPathIdMember* fn_710008c174(base::global::CRntVector<UnkPathIdMember>* list, u32 index);
