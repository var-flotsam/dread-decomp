#pragma once

// What a weapon hands the hit checks of the CWeaponMovement unit (fn_7100ac79d8 and the part number of
// fn_7100ac6ed0): the weak handle of the collision object that was hit.
// Inferred names, layouts and comments are unchecked unless marked.
#include "game_s2/WeakHandle.h"

struct UnkHitInfo {
    WeakHandle* source;  // its target is the collision object hit
};
