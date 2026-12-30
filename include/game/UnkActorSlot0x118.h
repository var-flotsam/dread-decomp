#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkGrabComponentFields.h"
#include "game/UnkXformNode.h"
#include "types.h"

// Calls the actor's vtable slot 0x118 with a transform and a pointer to a word.
inline void ActorSlot_0x118(UnkGrabComponentActor* actor, Transform* xform, s32* value) {
    reinterpret_cast<void (*)(UnkGrabComponentActor*, Transform*, s32*)>(actor->vtable[0x118 / 8])(actor, xform, value);
}
