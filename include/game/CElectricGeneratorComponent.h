#pragma once

// CElectricGeneratorComponent: functions of this translation unit that other files call (tools/tu_map.py unit 1587,
// 0x7100a7bfc0-0x7100a7df30). One declaration per symbol: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "types.h"

struct UnkSwitchable_la7d13c;
struct UnkGeneratorRecord_ovb0120;
struct UnkLight_la7d13c;
UnkGeneratorRecord_ovb0120* fn_7100a7cd10(base::global::CRntVector<UnkGeneratorRecord_ovb0120>* self, u32 index);
UnkLight_la7d13c* fn_7100a7cfc4(void* object);
UnkSwitchable_la7d13c* fn_7100a7cee8(void* object);
