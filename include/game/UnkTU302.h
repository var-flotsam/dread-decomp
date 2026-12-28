#pragma once

// UnkTU302: functions of this translation unit that other files call (tools/tu_map.py unit 302,
// 0x710021273c-0x7100215b6c). One declaration per symbol: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkNoArg.h"
#include "base/global/CRntVector.h"
#include "base/math/Vector3.h"
#include "types.h"

struct UnkTreeNode_l1eaca8;
void fn_710021273c(base::global::CRntVector<UnkTreeNode_l1eaca8>* self);
struct UnkBoxArray_l212794;
struct UnkBoxArray_l2128f4;
// The mean of the centres of a range of boxes, and their mean squared distance from a point. Callers leave the first
// argument unset.
base::math::Vector3 fn_7100212794(UnkNoArg, UnkBoxArray_l212794* boxes, u32 first, u32 last);
base::math::Vector3 fn_71002128f4(UnkNoArg, UnkBoxArray_l2128f4* boxes, u32 first, u32 last,
                                  const base::math::Vector3* center);
