#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/CClass.h"

// The gun the item list answers (fn_710083e9d4), asked through its table's slot 0x60.
struct UnkGunView : base::reflection::ReflectedObject {
    bool vf_0x60() {
        return reinterpret_cast<bool (*)(UnkGunView*)>((*reinterpret_cast<void***>(this))[0x60 / 8])(this);
    }
};
