#pragma once

// base::animation::CAnimationSkeletonTransformer: functions of its translation unit that other files use.
// One declaration per symbol: include this instead of declaring one. Names are placeholders.
#include <memory>

#include "types.h"

// Sets the transformer's shared animation. The flag, index and time are unused here; the blend
// transformer's override (fn_71000038f8) passes -1.0 as the time.
// src/base/animation/CAnimationSkeletonTransformer/CAnimationSkeletonTransformer_SetShared_ovb0069.cpp
void CAnimationSkeletonTransformer_SetSharedPtr(void* obj, std::shared_ptr<void> value, bool flag, s64 index, f32 time);
extern char g_unk_7101a190e8[];  // The skeleton transformers' base class vtable.
