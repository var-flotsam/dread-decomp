#pragma once

// IsLinkAttributeSet: functions of this translation unit that other files call (tools/tu_map.py unit 85,
// 0x71000e6ce0-0x71000e8728). One declaration per symbol: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/UnkReflTypedPtr.h"
#include "types.h"

struct UnkReflField_ovb0221;
struct UnkTunableFieldHandle;
bool fn_71000e750c(UnkTunableFieldHandle* field);
base::reflection::UnkReflTypedPtr fn_71000e7614(UnkReflField_ovb0221* self, const base::reflection::UnkReflTypedPtr* obj);
