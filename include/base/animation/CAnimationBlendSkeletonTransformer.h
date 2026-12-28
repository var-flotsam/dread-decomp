#pragma once

// CAnimationBlendSkeletonTransformer: functions and globals of this translation unit that other files use (tools/tu_map.py unit 10,
// 0x7100002e74-0x71000042b4). One declaration per symbol: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <memory>

#include "types.h"
extern char g_unk_7101a19018[];
// Sets the shared animation, starting a blend of `time`, limited to the bone mask `bone_mask_id` unless it is -1
// (src/base/animation/CAnimationBlendSkeletonTransformer/fn_71000038f8.cpp).
void fn_71000038f8(void* obj, std::shared_ptr<void> value, s32 flag, s64 bone_mask_id, f32 time);
