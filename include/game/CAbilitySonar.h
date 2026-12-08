#pragma once

// CAbilitySonar: functions and globals of this translation unit that other files use (tools/tu_map.py unit 434,
// 0x7100333544-0x710033a318). One declaration per symbol: include this instead of declaring one.
// Names and layouts are placeholders.
#include "base/global/CFilePathStrId.h"
#include "base/global/CStrId.h"
#include "types.h"

struct UnkIdPathPair_7100333544;
struct UnkRenderPool;
struct UnkSwitchObject;
void* fn_7100339d48(UnkRenderPool* pool, const base::global::CFilePathStrId* path, UnkSwitchObject** out, const base::global::CStrId* name);
void fn_7100333544(UnkIdPathPair_7100333544* self);
extern void* g_unk_7101a235c0[];
