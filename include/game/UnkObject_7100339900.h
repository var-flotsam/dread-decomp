#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

// An object that a factory of the render pool (fn_7100339900, fn_7100339d48, fn_71006cae2c) builds and files in the
// pool's map; the factory calls its slot 0x8 instead when fn_7100339a50, fn_7100339ea0 or fn_71006caf80 returns false.
// UnkSonarModel_ovb0085 (game/UnkSonarModel_ovb0085.h), UnkSwitchObject (game/UnkSwitchObject.h) and UnkModel
// (game/UnkModel.h) are other views of what these three build, in that order.
struct UnkObject_7100339900 {
    void** vtable;
    void vf_0x8() { reinterpret_cast<void (*)(UnkObject_7100339900*)>(vtable[1])(this); }
};
