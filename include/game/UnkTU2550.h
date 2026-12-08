#pragma once

// UnkTU2550: functions of this translation unit that other files call (tools/tu_map.py unit 2550,
// 0x7100dde0c8-0x7100ddebbc). One declaration per function: include this instead of declaring one.
// Names and layouts are placeholders.
#include "types.h"

struct UnkIceShard_ovb0122;
struct UnkGameObject_0x150;
struct UnkGameObject_0x60;
void fn_7100dde0c8(UnkGameObject_0x150* self);
void fn_7100dde718(UnkGameObject_0x60* self);
// Takes the next marker from the pool the shard names and places, sizes and colours it; returns it.
struct UnkMarker_dde3e4;
UnkMarker_dde3e4* fn_7100dde3e4(UnkGameObject_0x150* self, const UnkIceShard_ovb0122* shard);
