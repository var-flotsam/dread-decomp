#pragma once

// UnkTU116: functions and globals of this translation unit that other files use (tools/tu_map.py unit 116,
// 0x7100140bbc-0x710014194c). One declaration per symbol: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "types.h"

struct UnkSwitchObject116;
struct UnkTaggedObject116_ovb0168;

extern char g_unk_7101a1be28[];
void fn_7100140bbc(UnkTaggedObject116_ovb0168* self, const base::global::CStrId* name);
void fn_7100140e4c(UnkSwitchObject116* self, bool enable);
