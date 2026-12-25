#pragma once

// CActorDef: functions of this translation unit that other files call (tools/tu_map.py unit 345,
// 0x7100254abc-0x7100257370). One declaration per symbol: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "types.h"

struct UnkActorDef345;
struct UnkActorDefEntry345;
struct UnkActorDefFlags345;
struct UnkActorDefObject_l255ce8;
struct UnkCounted_71011934b0;
struct UnkKey_71011934b0;
UnkCounted_71011934b0* fn_7100255ce8(const base::global::CStrId& name, UnkKey_71011934b0* const* key,
                                     UnkActorDefObject_l255ce8* object);
struct UnkActorDef_A1b71;
struct UnkActorDefEntry_A1b71;
UnkActorDefEntry_A1b71* CActorDef_FindComponentByType(const UnkActorDef_A1b71* self, const char* name);
bool fn_7100255268(const UnkActorDefFlags345* self);
UnkActorDefEntry345* fn_7100255368(const UnkActorDef345* self, const u64* id);
