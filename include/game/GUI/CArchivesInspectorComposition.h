#pragma once

// CArchivesInspectorComposition: functions of this translation unit that other files call (tools/tu_map.py unit 1651,
// 0x7100af1f4c-0x7100af37b4). One declaration per function: include this instead of declaring one.
// Inferred names, layouts and comments are unchecked unless marked.
#include "types.h"

struct UnkTutorialRequest;
void fn_7100af3364(void* set, UnkTutorialRequest* const* request);  // Queues the set's callbacks with `request`.
