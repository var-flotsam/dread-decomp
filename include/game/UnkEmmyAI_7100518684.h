#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/UnkReflCast.h"
#include "game/CBlackboard.h"
#include "types.h"

// The CEmmyAIComponent as fn_7100518684 and fn_7100518abc see it: the class getter in slot 0 and its blackboard.
struct UnkEmmyAI_7100518684 : base::reflection::ReflectedObject {
    u8 pad_0x8[0x1258];
    CBlackboard blackboard;  // 0x1260
};
