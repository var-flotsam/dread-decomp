#pragma once

// UnkTU426: functions and globals of this translation unit that other files use (tools/tu_map.py unit 426,
// 0x71002f650c-0x71002f8194). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkStrIdPathPair.h"
#include "base/global/CStrId.h"
#include "types.h"

struct UnkNode;
struct UnkNode_71002f7324;
struct UnkResourceHandle;
struct UnkResourceManager;
void fn_71002f6ac0(void* member);
UnkResourceHandle fn_71002f7048(UnkResourceManager* manager, const UnkStrIdPathPair& ids);
void fn_71002f75ac(void* self, void* arg, u32 flags);
UnkNode_71002f7324** fn_71002f7a2c(void* buckets, u32 index);
extern UnkResourceManager* g_unk_71726ae8a8;
extern void* g_unk_7101a22398[];
extern char g_unk_7101a222e8[];
bool fn_71002f70b0(UnkResourceManager* self, const base::global::CStrId* first, const base::global::CStrId* second);
