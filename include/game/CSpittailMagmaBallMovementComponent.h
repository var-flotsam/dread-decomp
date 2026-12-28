#pragma once

// CSpittailMagmaBallMovementComponent: functions of this translation unit that other files call (tools/tu_map.py unit 1069,
// 0x71006c9fa0-0x71006cb374). One declaration per symbol: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CFilePathStrId.h"
#include "base/global/CStrId.h"
#include "types.h"

struct UnkSpittailMagmaBallMovement;
struct UnkModel;
struct UnkRenderPool;
// Creates a model in the pool, loaded from `path` unless it is empty; returns its scene node.
void* fn_71006cae2c(UnkRenderPool* pool, const base::global::CFilePathStrId& path, UnkModel** out,
                    base::global::CStrId* name);
void fn_71006ca5d4(UnkSpittailMagmaBallMovement* self, void* c);
