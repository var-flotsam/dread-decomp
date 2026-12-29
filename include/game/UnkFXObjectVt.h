#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkFXObject.h"

struct UnkFXObjectVt {
    void* pad_0x0[3];
    int (*GetKind)(UnkFXObject*);  // 0x18
    void* pad_0x20[12];
    void (*Apply)(UnkFXObject*);  // 0x80
};
