#pragma once

// UnkTU2648: functions and globals of this translation unit that other files use (tools/tu_map.py unit 2648,
// 0x710103d05c-0x7101042cbc). One declaration per symbol: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/reflection/UnkReflObjectRead.h"
#include "types.h"

struct UnkResKey;
struct UnkIdMap_l03f804;
struct UnkIdNode_l03f804;
base::global::CStrId fn_710103edc0(const UnkResKey& key);
UnkIdNode_l03f804* fn_710103f804(UnkIdMap_l03f804* self, const base::global::CStrId* key);
extern UnkParseCallbacks g_unk_71729fc168 __attribute__((visibility("hidden")));
