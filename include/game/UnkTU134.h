#pragma once

// UnkTU134: functions of this translation unit that other files call (tools/tu_map.py unit 134,
// 0x710014699c-0x71001478bc). One declaration per symbol: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkXformNode.h"
#include "types.h"

struct UnkMissilePart;
struct UnkFxObject_ovb0041;
struct UnkSwitchObject;
void fn_7100146dac(UnkSwitchObject* self, bool enable);
void fn_7100146d84(UnkFxObject_ovb0041* fx, const base::math::Vector3* position);
void fn_7100146d98(UnkFxObject_ovb0041* fx, const base::math::Vector3* angle);
bool fn_7100146c50(UnkMissilePart* part, u32 a, void* data, u32 b);
extern char g_unk_7101a1c9e0[];  // The tagged object's vtable group (primary at +0x10, the second at +0x1d0).
