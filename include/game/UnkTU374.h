#pragma once

// UnkTU374: functions of this translation unit that other files call (tools/tu_map.py unit 374,
// 0x71002b525c-0x71002b563c). One declaration per symbol: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkNavMeshItem;
struct UnkNavLoadLink;
void fn_71002b52a4(UnkNavLoadLink*);
// Builds an item's link to another item (0x40 bytes) from that item.
void fn_71002b525c(UnkNavLoadLink* self, UnkNavMeshItem* item);
