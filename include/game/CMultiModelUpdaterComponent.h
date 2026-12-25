#pragma once

// CMultiModelUpdaterComponent: functions of this translation unit that other files call (tools/tu_map.py unit 1426,
// 0x710093776c-0x7100939af0). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CFilePathStrId.h"
#include "base/global/CStrId.h"
#include "types.h"

struct UnkMultiModel_l93852c;
namespace base::core { class CAssetLink; }
struct UnkModelValue_b0119;
struct UnkModelEntry_A5_b67;
struct UnkMultiModel_A5_b67;
bool fn_7100938fcc(UnkMultiModel_A5_b67* self, UnkModelEntry_A5_b67* entry);
bool CMultiModelUpdaterComponent_SelectModelByName(void* updater, const u64* id);
void fn_7100938dec(base::core::CAssetLink* self);
void fn_7100939804(UnkModelValue_b0119* self, const UnkModelValue_b0119* other);
bool CMultiModelUpdaterComponent_AddModel(UnkMultiModel_l93852c* self, const base::global::CStrId* name, const base::global::CFilePathStrId* path);
