#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

class CLifeComponent;

// Slot 0x180 of a CLifeComponent, which fn_710116089c calls with two flags. An actor has one at +0x1b8 and its
// CPlayerLifeComponent at +0x1c0 (game/UnkActor.h). UnkPlayerObject (game/UnkPlayerObject.h) has the same slot, for
// the object at +0x1c0.
static inline void CallLifeComponentSlot0x180(CLifeComponent* component, bool a, bool b) {
    typedef void (*Slot)(CLifeComponent*, bool, bool);
    reinterpret_cast<Slot>((*reinterpret_cast<void***>(component))[0x180 / 8])(component, a, b);
}
