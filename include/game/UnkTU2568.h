#pragma once

// UnkTU2568: functions and globals of this translation unit that other files use (tools/tu_map.py unit 2568,
// 0x7100ebf278-0x7100ec32c0). One declaration per symbol: include this instead of declaring one.
// Names and layouts are placeholders.
#include "base/global/CRntVector.h"
#include "game/UnkNavMeshManager.h"
#include "base/math/CVector.h"
#include "types.h"

struct UnkNavQuery;
struct UnkNavMeshNodePool_0x70;
struct Result;
struct UnkNavMeshManager;

extern void* g_unk_7101ca9f90[];
bool fn_7100ebfd4c(UnkNavMeshManager*, const UnkSweep2D*, u16, Result*, u32, f32, f32);
void fn_7100ebf2fc(UnkNavMeshNodePool_0x70* self, u32 count, u32 unused, u32 flags, base::IAllocator* allocator);
bool fn_7100ebfa6c(UnkNavMeshManager* self, UnkNavQuery* query, void* path);
bool fn_7100ec14e4(void* self, const base::math::CVector3D* a, const base::math::CVector3D* b, u32 c, u32 d);
