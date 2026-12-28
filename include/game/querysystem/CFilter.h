#pragma once

// CFilter: functions of this translation unit that other files call (tools/tu_map.py unit 383,
// 0x71002bda60-0x71002c12bc). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkUnit392Filter_b69;
struct UnkQueryParam;
void CFilter_Construct(UnkQueryParam* self);
int fn_71002bee84(UnkUnit392Filter_b69* filter, void* context, void* arg);
