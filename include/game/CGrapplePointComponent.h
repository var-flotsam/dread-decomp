#pragma once

// CGrapplePointComponent: functions and globals of this translation unit that other files use (tools/tu_map.py unit 1278,
// 0x7100821f40-0x71008234b4). One declaration per symbol: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "types.h"

struct CBlackboard;
struct UnkGrapplePoint_b49;
struct UnkGrappleUsed_A4_b76;
struct UnkProperty;
extern UnkProperty g_unk_71727235d0;  // "Used".
extern UnkProperty g_unk_71727235f8;  // "Position".
base::global::CStrId fn_7100822a1c(UnkGrappleUsed_A4_b76* self);
void CGrapplePointComponent_LoadFromBlackboard(UnkGrapplePoint_b49* self, CBlackboard* blackboard);
