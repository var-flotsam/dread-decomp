#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkActor.h"

// An attack (CAttack) as far as its owner.
struct UnkAttackOwnerView {
    void** vtable;
    UnkActor* owner;  // 0x8
};
