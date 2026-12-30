#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "reflected/GUI/CButton.h"
#include "types.h"

// Calls slot 0x270 of a button's vtable, which GUI::CButton does not declare.
inline void CallButtonSlot_0x270(GUI::CButton* button, u32 value) {
    void** vtable = *reinterpret_cast<void***>(button);
    reinterpret_cast<void (*)(GUI::CButton*, u32)>(vtable[0x270 / 8])(button, value);
}
