#pragma once

// CGooplotAIComponent: functions and globals of this translation unit that other files use (tools/tu_map.py unit 851,
// 0x710059969c-0x710059c5d8). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "types.h"

struct UnkGooplotAI_l59b0c0;
struct UnkGooplotAI;
namespace base::math { struct Vector3; }
void fn_710059aa2c(UnkGooplotAI* ai);
// Tells the AI component a jump has started (the jump attacks' leaps call it first).
void fn_710059ae78(UnkGooplotAI* ai);
// Takes the last jump point off the list (game/CGooplotAIComponentLayout.h) and returns it; with none left, the
// owner's up axis.
base::math::Vector3 fn_710059b7ec(UnkGooplotAI* self);
extern void* g_unk_7101a4d0c8[];  // The component's vtable.
extern void* g_unk_7101a4d8b8[];
void fn_710059b0c0(UnkGooplotAI_l59b0c0* self, const base::math::CVector3D* dir, bool arg2, bool arg3);
