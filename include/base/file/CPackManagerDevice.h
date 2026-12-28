#pragma once

// CPackManagerDevice: functions of this translation unit that other files call (tools/tu_map.py unit 66,
// 0x7100089284-0x710008b6d4). One declaration per symbol: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/file/UnkFileDevice.h"
#include "base/global/CFilePathStrId.h"
#include "base/CDeviceQueue.h"
#include "types.h"

struct UnkFilePathList;
struct UnkFileRequestArgs;
// Unloads the file `path`.
void fn_710008987c(base::file::UnkFileDevice* self, const base::global::CFilePathStrId* path, u32 flags);
bool fn_7100089754(base::file::UnkFileDevice* self, const base::global::CFilePathStrId* path, bool a, u32 b, const UnkFileRequestArgs* args);
void fn_71000898c4(base::file::UnkFileDevice* self);
bool fn_710008aa90(base::file::UnkDevice* packs, const base::global::CFilePathStrId& path);
void fn_7100089894(base::file::UnkFileDevice* self);
// Lists the files under `path` into `out`.
void fn_7100089eec(base::file::UnkFileDevice* self, const base::global::CFilePathStrId* path, UnkFilePathList* out);
// Unloads the pack at `path`.
bool fn_7100089ef4(base::file::UnkFileDevice* self, const base::global::FilePathStrIdBase* path);
void fn_710008989c(base::file::UnkFileDevice* self);
void fn_7100089850(base::file::UnkFileDevice* self, const base::global::CFilePathStrId* path, u32 flags);
bool fn_7100089864(base::file::UnkFileDevice* self, const base::global::CFilePathStrId* path);
