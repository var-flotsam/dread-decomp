#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "reflected/CCharacterMovement.h"

struct UnkCharacterMovement;

// Slot 0x2a8 of a CCharacterMovement, whose result fn_7100977e50 takes. UnkObject_7100977c88
// (game/UnkObject_7100977c88.h) and UnkEntryMovement (game/UnkEntryMovement.h) are other views of the object, with the
// same slot.
static inline UnkCharacterMovement* CallSlot0x2a8(CCharacterMovement* movement) {
    typedef UnkCharacterMovement* (*Slot)(CCharacterMovement*);
    return reinterpret_cast<Slot>((*reinterpret_cast<void***>(movement))[0x2a8 / 8])(movement);
}
