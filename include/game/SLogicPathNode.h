#pragma once

// SLogicPathNode: functions of this translation unit that other files call (tools/tu_map.py unit 2657,
// 0x7101053e24-0x7101061fa0). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "types.h"

struct UnkPathPoint_l4e1d14;
struct UnkVec3Result;
struct UnkPathPointVec;
struct UnkPathPointInit;
struct UnkSwarmPath_l73f888;
struct UnkPathPoints;
struct UnkMinimapPath_CMinimapData;
struct UnkArgObj;
struct UnkDashPath;
struct UnkInsertTarget;
struct UnkMinimapPathPoint;
UnkMinimapPathPoint fn_71010596ac(void* path, u32 index, f32 t);
f32 fn_7101059514(UnkDashPath* path);
void fn_7101059794(f32 distance, UnkDashPath* path, u32* index, f32* fraction);
void fn_710106146c(UnkInsertTarget* target, const UnkArgObj* obj, u32 value);
void fn_71010592b0(UnkMinimapPath_CMinimapData* path, const base::math::CVector3D* point);  // Adds a point.
extern char g_unk_7101cac8f0[];
f32 fn_71010598e0(UnkPathPoints* self, u32 a, u32 b);
void fn_7101059318(UnkSwarmPath_l73f888* path, const UnkPathPointInit* point);
void fn_71010590c0(UnkPathPoint_l4e1d14* point, const UnkVec3Result* position);
void fn_7101059a58(UnkPathPointVec* self, u32 index);
