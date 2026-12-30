#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkPlayer.h"
#include "game/UnkSamusMovement.h"
#include "types.h"

// Whether the state machine (+0x2cf8) of the player's CSamusMovement (+0x208) has a current state (+0x2d08) and its
// id is 6.
inline bool IsInMovementState6(const UnkPlayer* player) {
    const UnkSamusMovement* movement = reinterpret_cast<const UnkSamusMovement*>(player->field_0x208);
    return movement && movement->mode && movement->mode->kind == 6;
}
