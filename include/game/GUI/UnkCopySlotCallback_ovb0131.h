#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/GUI/UnkCopySlotButton_ovb0131.h"

// A callback: an object and a function to call on it.
struct UnkCopySlotCallback_ovb0131 {
    UnkCopySlotButton_ovb0131* object;
    void (*function)(UnkCopySlotButton_ovb0131*);
};
