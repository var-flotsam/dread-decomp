#pragma once

// SAnimConfig: functions of this translation unit that other files call (tools/tu_map.py unit 2567,
// 0x7100eb695c-0x7100ebf278). One declaration per symbol: include this instead of declaring one.
// Inferred names, layouts and comments are unchecked unless marked.
#include "types.h"

struct UnkMinimapDrawList;
struct UnkMinimapMarkerArg;
struct UnkMinimapMarkerColor;
void fn_7100eb8a20(UnkMinimapDrawList* lists0, UnkMinimapDrawList* lists3, UnkMinimapDrawList* lists1, const void* shape, const UnkMinimapMarkerColor& color, const UnkMinimapMarkerArg& arg);
