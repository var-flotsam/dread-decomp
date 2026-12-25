#pragma once

// CMaterialFXComponent: functions and globals of this translation unit that other files use (tools/tu_map.py unit 1418,
// 0x7100925fbc-0x7100927670). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector4D.h"
#include "types.h"

struct UnkMaterialFX_b49a4;
struct UnkKey;
struct UnkTable_926874;
struct UnkMagnetColorChange_b0086;
struct UnkMagnetFx_b0086;
void CMaterialFXComponent_AddOrReplaceColorChange(UnkMagnetFx_b0086* fx, UnkMagnetColorChange_b0086* change);
extern char g_unk_7101a833b0[];
void fn_71009272c4(UnkMagnetColorChange_b0086* self, u32 index, bool flag, const base::math::UnkVector4D* from, const base::math::UnkVector4D* to, f32 time);
void fn_7100926874(UnkTable_926874* self, const UnkKey& key, u32 id, const base::math::CVector4D& a, const base::math::CVector4D& b, u32 kind, u32 value, f32 weight);
void fn_7100926494(UnkMaterialFX_b49a4* self, s32 index);
