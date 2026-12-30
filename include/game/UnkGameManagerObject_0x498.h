#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

// The object at +0x498 of the game manager (UnkGameManager::field_0x498 in game/UnkGameManager.h).
// UnkPopUpService_b5fde0 (game/GUI/UnkPopUpService_b5fde0.h) and UnkNamedMode (game/UnkTU2553.h) are other views.
struct UnkGameManagerObject_0x498 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual void vf_0x38();
    virtual void vf_0x40();
    virtual void vf_0x48();
    virtual void vf_0x50();
    virtual void vf_0x58();
    virtual void vf_0x60();
    virtual bool vf_0x68();
};
