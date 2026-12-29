#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/CClass.h"
#include "game/UnkActor.h"
#include "types.h"

struct UnkPlasmaHitComponent_l6b5c00 {
    virtual const base::reflection::CType* GetClass();
    u8 pad_0x8[0x28];
    UnkActor* actor;  // 0x30
};
