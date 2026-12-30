#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkKraidCreatureVec.h"
#include "reflected/CMovementComponent.h"

// Slot 0x210 of an actor's CMovementComponent (+0x1f0).
static inline UnkKraidCreatureVec CallSlot0x210(CMovementComponent* movement) {
    typedef UnkKraidCreatureVec (*Slot)(CMovementComponent*);
    return reinterpret_cast<Slot>((*reinterpret_cast<void***>(movement))[0x210 / 8])(movement);
}
