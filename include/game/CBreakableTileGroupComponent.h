#pragma once

// CBreakableTileGroupComponent: functions and globals of this translation unit that other files use (tools/tu_map.py unit 1167,
// 0x71007534a8-0x7100762388). One declaration per symbol: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkTUProperty.h"
#include "base/global/CRntVector.h"
#include "game/UnkTileRecordElem_b43a2.h"
#include "types.h"

struct UnkTileRecordElem_b43a2;

extern char g_unk_7101a6e3d8[];
extern UnkProperty g_unk_7172711538;
extern UnkProperty g_unk_7172711560;
template <class V>
struct UnkIdMap;
struct UnkOwnedList;
void fn_7100760774(UnkIdMap<UnkOwnedList>* self, u32 capacity);
void fn_71007613d8(base::global::CRntVector<UnkTileRecordElem_b43a2>* self, u32 capacity);
void fn_71007582a4(UnkTileRecordElem_b43a2* self);
