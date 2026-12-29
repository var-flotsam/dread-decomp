#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/RefCounted.h"

struct UnkBossLinkedActor_l3b0300;

struct UnkBossLinkTarget_l3b0300 : base::RefCounted {
    UnkBossLinkedActor_l3b0300* actor;  // 0x10
};
