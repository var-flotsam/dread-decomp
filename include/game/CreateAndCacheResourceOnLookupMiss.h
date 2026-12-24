#pragma once

// CreateAndCacheResourceOnLookupMiss: functions of this translation unit that other files call (tools/tu_map.py unit 2729,
// 0x7101192c5c-0x7101196284). One declaration per symbol: include this instead of declaring one.
// Inferred names, layouts and comments are unchecked unless marked.
#include "base/global/CStrId.h"
#include "game/UnkSpawnDefRef_b52.h"
#include "types.h"

struct UnkActorDefFactory;
// The loaded actor definition of that type.
UnkSpawnDefRef_b52 fn_710119396c(UnkActorDefFactory* factory, const base::global::CStrId* type);
