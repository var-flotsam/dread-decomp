#pragma once

// UnkTU167: functions of this translation unit that other files call (tools/tu_map.py unit 167,
// 0x7100150b50-0x710015142c). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkWidgetArg;
struct UnkWidgetMember;
void** fn_7100150b50(u32* count);
UnkWidgetMember fn_7100151150(UnkWidgetArg* a);
UnkWidgetMember fn_7100151360(UnkWidgetArg* a);
UnkWidgetMember fn_71001512a0(UnkWidgetArg* a);
f32 fn_7100150e50();
