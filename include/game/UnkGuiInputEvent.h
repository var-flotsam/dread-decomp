#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

// An input event as GUI::CDialogComposition, GUI::CPowerDescriptionComposition and GUI::CMissionLog take it:
// its kind, and whether it was handled.
struct UnkGuiInputEvent {
    u8 pad_0x0[0x8];
    s32 kind;  // 0x8
    u8 pad_0xc[0x1a - 0xc];
    bool handled;  // 0x1a
};
static_assert(__builtin_offsetof(UnkGuiInputEvent, handled) == 0x1a, "UnkGuiInputEvent layout");
