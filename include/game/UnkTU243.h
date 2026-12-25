#pragma once

// UnkTU243: functions of this translation unit that other files call (tools/tu_map.py unit 243,
// 0x71001b4aac-0x71001b76ec). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkBillboard;

void fn_71001b7128(void* target, void* resource, u32 index);
void fn_71001b4de8(UnkBillboard* self);
struct UnkBillboardFlags;
UnkBillboardFlags* fn_71001b7100(UnkBillboardFlags* self, bool value);
void fn_71001b7550(char* self, u32 value);
void fn_71001b7584(char* self, u32 mode);
