#pragma once

// UnkTU364: functions of this translation unit that other files call (tools/tu_map.py unit 364,
// 0x71002879ec-0x7100288e2c). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkIdKindKey.h"
#include "base/global/CRntVector.h"
#include "game_s2/UnkOwnedList.h"
#include "types.h"
struct UnkNavMesh;
struct UnkSideTable_l2879ec;
void fn_71002879ec(UnkSideTable_l2879ec* self, UnkNavMesh* mesh);  // Constructs a mesh's table of side flags.
UnkOwnedList* GetOrGrowOwnedListAt(base::global::CRntVector<UnkOwnedList>* self, u32 index);
void fn_7100288320(void* self, u16 a, u8 b);
void fn_7100288634(void* self, u16 a, u8 b);
void fn_7100288a0c(void* set, UnkIdKindKey* key);
