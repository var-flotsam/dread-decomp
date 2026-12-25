#pragma once

// CAnimTreeElement: functions of this translation unit that other files call (tools/tu_map.py unit 402,
// 0x71002db7a4-0x71002dbcf0). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkAnimatedNode_ovb0138;
struct UnkNodeOwner_ovb0138;
struct UnkPairOwner;
struct UnkValueSource;
UnkValueSource** fn_71002dba48(UnkPairOwner* self);
UnkNodeOwner_ovb0138* fn_71002dbb7c(UnkAnimatedNode_ovb0138* self);
