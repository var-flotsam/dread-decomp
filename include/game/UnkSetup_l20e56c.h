#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkDrawParent_b260.h"
#include "game/UnkItemList_b260.h"

struct UnkSetup_l20e56c {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void Prepare(UnkDrawParent_b260* parent);                      // vf_0x20
    virtual void Collect(UnkItemList_b260* list, void*** out, bool flag);  // vf_0x28
};
