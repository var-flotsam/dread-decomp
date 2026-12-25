#pragma once
// UnkTU258: functions and globals that the unit 258 draw-pass handlers
// (src/game/UnkTU258/) call and that no other header declares. One declaration per symbol: include
// this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector4D.h"
#include "types.h"
namespace base::math { struct Matrix44; }
struct UnkRenderCmd_b0247;
struct UnkGfx258_b0247;
struct UnkDrawState2_b0247;
struct UnkGfx_l1d010c;  // src/game/UnkTU259/UnkTU259_BindItem_l1d010c.cpp
struct UnkDrawItem_l1d010c;
struct UnkCachedMatrix_7100196674;  // src/game_s1/fn_7100196674.cpp
struct UnkSize_7100196674;
struct UnkNamedEntries_710016b194;  // src/base/UnkUnit207/UnkUnit207_ReleaseEntry_b51.cpp
bool fn_7100196e80(UnkRenderCmd_b0247* cmd);
void fn_71001d010c(UnkGfx_l1d010c* self, UnkDrawItem_l1d010c* item, bool flag);  // Binds a render item.
void fn_71001d03f8(UnkGfx258_b0247* self, void* arg, bool a, bool b);
base::math::Matrix44* GetCachedXformMatrixAdjustedByAspectRatio(UnkCachedMatrix_7100196674* self, const UnkSize_7100196674* size);
base::math::Matrix44* fn_7100196248(UnkDrawState2_b0247* self, const void* size);
void* fn_710016b0ec(UnkNamedEntries_710016b194* self, u32 index);
void fn_710016b194(UnkNamedEntries_710016b194* self, u32 index);
extern const base::math::CVector4D g_unk_7101647b1c __attribute__((visibility("hidden")));
