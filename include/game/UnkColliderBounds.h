#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkCollider.h"

// The collider with its bounding box brought up to date (vf_0x98) when it is stale.
inline const UnkCollider& UnkColliderWithBounds(UnkCollider* collider) {
    if (collider->dirty)
        collider->UpdateBounds();
    return *collider;
}
