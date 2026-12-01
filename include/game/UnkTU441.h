#pragma once

// UnkTU441: functions and globals of this translation unit that other files use (tools/tu_map.py unit 441,
// 0x710035d4e0-0x710035debc). One declaration per symbol: include this instead of declaring one.
// Names and layouts are placeholders.
#include "base/global/CFilePathStrId.h"
#include "base/global/CStrId.h"
#include "types.h"

struct UnkRenderItemPair_b64a2;
struct UnkQuadNode_ovb0259;

extern u32 g_unk_71726b21d4 __attribute__((visibility("hidden")));  // Live pairs.
UnkQuadNode_ovb0259* fn_710035d9e0(void* pool, const base::global::CFilePathStrId* path, UnkQuadNode_ovb0259** out, const base::global::CStrId* name);
void fn_710035d4e0(void* member);
void fn_710035d4ec(UnkRenderItemPair_b64a2* self);
void fn_710035d558(UnkRenderItemPair_b64a2* self);
