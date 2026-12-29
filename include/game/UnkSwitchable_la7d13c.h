#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.

struct UnkSwitchable_la7d13c {
    void** vtable;
    void vf_0x168(bool on) {
        reinterpret_cast<void (*)(UnkSwitchable_la7d13c*, bool)>(vtable[0x168 / 8])(this, on);
    }
};
