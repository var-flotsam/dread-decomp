#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkFlockingSwarmController.h"
#include "types.h"

// Calls the virtual function without arguments at this offset in the vtable.
inline void CallFlockingSwarmSlot(UnkFlockingSwarmController* self, u32 offset) {
    reinterpret_cast<void (*)(UnkFlockingSwarmController*)>(self->vtable[offset / 8])(self);
}
