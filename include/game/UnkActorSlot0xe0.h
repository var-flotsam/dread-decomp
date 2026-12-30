#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkActor.h"

// Slot 0xe0 of an actor.
static inline void CallActorSlot0xe0(UnkActor* actor) {
    typedef void (*Slot)(UnkActor*);
    reinterpret_cast<Slot>((*reinterpret_cast<void***>(actor))[0xe0 / 8])(actor);
}
