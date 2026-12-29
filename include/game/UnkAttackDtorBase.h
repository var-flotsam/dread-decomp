#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CAttack.h"

// The base of the attacks embedded in an AI component, as the component destroys them: CAttack's table word
// and its destructor (fn_71003606c0), called out of line.
struct UnkAttackDtorBase {
    void** vtable;
    ~UnkAttackDtorBase() { fn_71003606c0(this); }
};
