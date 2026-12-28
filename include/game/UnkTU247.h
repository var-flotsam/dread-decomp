#pragma once

// UnkTU247: functions of this translation unit that other files call (tools/tu_map.py unit 247,
// 0x71001bbb3c-0x71001bc2dc). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "types.h"

struct UnkBinderNames_71001bbfa8;
struct UnkV4_b47;
struct UnkResetOwner;
void fn_71001bc068(UnkResetOwner*);
void fn_71001bc10c(void* p, const UnkV4_b47* colour, bool flag);
void fn_71001bbfa8(UnkBinderNames_71001bbfa8* self, const base::global::CStrId* name);
