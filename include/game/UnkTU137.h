#pragma once

// UnkTU137: functions of this translation unit that other files call (tools/tu_map.py unit 137,
// 0x7100147c4c-0x7100147d9c). One declaration per symbol: include this instead of declaring one.
// Inferred names, layouts and comments are unchecked unless marked.
#include "base/global/CStrId.h"
#include "types.h"

struct UnkTaggedObject;
struct UnkModelInstance;
void fn_7100147c4c(UnkModelInstance* self, const base::global::CStrId* name);
void fn_7100147ca4(UnkTaggedObject* self);
