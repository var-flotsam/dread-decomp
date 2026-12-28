#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CGoliathXBurstProjectionBombMovement.h"
#include "game/UnkCopiedVector.h"

struct UnkPushedVector : UnkCopiedVector<UnkValues3> {
    UnkPushedVector& operator=(const UnkPushedVector& other);
};
