#pragma once

// CAsset: functions of this translation unit that other files call (tools/tu_map.py unit 24,
// 0x7100016890-0x7100018a44). One declaration per function: include this instead of declaring one.
// Names and layouts are placeholders.
#include "base/UnkCache.h"
#include "base/UnkStrIdPathPair.h"
#include "types.h"

struct UnkRefCounted_2f7324;
struct UnkAssetResRef;
struct UnkRecord80;
void fn_7100016f88(void* self);
void fn_7100016ad8(void* self);
void fn_7100017ba0(UnkRecord80* self, const UnkRecord80* other);
void fn_7100017ce8(UnkRecord80* record);  // The record's destructor.

// The resource the ids name (fn_710002038c in the resource registry) when both are set; an empty
// reference otherwise. `self` is not read.
UnkAssetResRef fn_7100017878(void* self, const UnkStrIdPathPair* ids);
// Defined in this unit and called from other units' files (placeholder name).
void fn_7100017390(UnkRefCounted_2f7324* object, base::UnkLoadRequest* visitor);
