#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkSamusInputMovement.h"
#include "game/UnkTU437.h"
#include "types.h"

// Whether the object's byte at +0x360 is set and fn_710034f8dc returns false for it.
inline bool UnkSamusAim_Test_710034f8dc(UnkSamusAim* aim) {
    return aim->field_0x360 && !fn_710034f8dc(reinterpret_cast<UnkAimComponent_34f8dc*>(aim));
}
