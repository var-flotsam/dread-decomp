#pragma once

// UnkTU357: functions of this translation unit that other files call (tools/tu_map.py unit 357,
// 0x710028659c-0x71002871cc). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "types.h"

struct UnkNavMeshHits;
struct UnkWeakTarget;
struct UnkActor_7100286798;
struct UnkNavQuery;
struct UnkStruct_7100286624;
struct UnkStruct_7100286798;
void fn_710028659c(UnkNavQuery* self);
void fn_7100286624(UnkStruct_7100286624* self);
void InitNavQueryFromActor(UnkStruct_7100286798* self, UnkActor_7100286798* actor);
UnkWeakTarget* fn_7100286ad4(void* owner);
void fn_7100286920(UnkNavQuery* self, const base::math::CVector2D* point, u16 cell, u8 side);
void fn_7100286964(UnkNavQuery* self, const base::math::CVector2D* start, u16 cell, UnkNavMeshHits* hits);
