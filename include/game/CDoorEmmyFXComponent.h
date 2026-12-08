#pragma once

// CDoorEmmyFXComponent: functions and globals of this translation unit that other files use (tools/tu_map.py unit 1213,
// 0x71007b4fac-0x71007b7380). One declaration per symbol: include this instead of declaring one.
// Names and layouts are placeholders.
#include "base/global/CStrId.h"
#include "types.h"

struct UnkDoorEmmyFX;
struct UnkDoorList_b0193;
UnkDoorList_b0193* fn_71007b5d90();

struct UnkDoorEmmyFX_b50;
void CDoorEmmyFXComponent_SetEmmyChaseKey(UnkDoorEmmyFX_b50* self, bool add);
void fn_71007b5c48(UnkDoorEmmyFX* self, bool on);
extern base::global::CStrId g_unk_717271a590 __attribute__((visibility("hidden")));
