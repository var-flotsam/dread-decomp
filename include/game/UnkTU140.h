#pragma once

// UnkTU140: functions and globals of this translation unit that other files use (tools/tu_map.py unit 140,
// 0x710014803c-0x7100149bec). One declaration per symbol: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "game/UnkXformNode.h"
#include "base/global/CFilePathStrId.h"
#include "types.h"

struct UnkSceneSpan;
struct UnkTrailColor_ovb0137;
struct UnkRenderPool;
struct UnkColorArg_710050f26c;
struct UnkSceneObject;

extern char g_unk_7101a1cbe8[];
bool fn_710014826c(UnkSceneObject*, u32, u32, UnkColorArg_710050f26c, bool, f32);
void* fn_7100149930(UnkRenderPool* pool, void* a, UnkSceneObject** out, base::global::CStrId* name);
void fn_7100149460(UnkSceneObject* object, const base::math::Vector3* position);
void fn_71001494f8(void* slot, u32 kind, u32 mode, base::global::CFilePathStrId* path, u32 flags);
bool fn_7100148190(UnkSceneObject* self, u32 kind, UnkTrailColor_ovb0137 color, u32 mode, f32 sizeX, f32 sizeY,
                   f32 sizeZ);
// Restarts a scene object with a mode, a count and three lists.
void fn_7100148128(UnkSceneObject* self, u32 mode, u32 count, const UnkSceneSpan& positions, const UnkSceneSpan& colors, const UnkSceneSpan& indices);
void fn_71001494e4(UnkSceneObject* self, bool flag);
