#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.

struct UnkAmiiboChild_laf0d38 {
    void** vtable;

    void PlayAnimation(const char* name, bool flag) {
        reinterpret_cast<void (*)(UnkAmiiboChild_laf0d38*, const char*, bool)>(vtable[0x1e8 / 8])(this, name, flag);
    }
};
