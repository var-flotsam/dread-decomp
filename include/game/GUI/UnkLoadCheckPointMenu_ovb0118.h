#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkGuiEvent.h"
#include "types.h"

struct UnkLoadCheckPointMenu_ovb0118 {
    void** vtable;
    u8 pad_0x8[0x2d4];
    bool busy;  // 0x2dc

    void vf_0xb8(UnkGuiEvent* event) {
        reinterpret_cast<void (*)(UnkLoadCheckPointMenu_ovb0118*, UnkGuiEvent*)>(vtable[0xb8 / 8])(this, event);
    }
};
