#pragma once

// A callback in the frostbite component's set at +0x2e0 (fn_710088d004 adds one, fn_710088c874 removes it), called
// when the owner freezes or thaws. FrostbiteChange is an inferred name for what it is given by address; CAIAttackComponent's
// (fn_7101135974) reads the flag at +0x8 of it, which says which of the two; it is not laid out here.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/DeferredSet.h"

struct FrostbiteChange;
using FrostbiteCallback = base::DeferredCallback<const FrostbiteChange*>;
static_assert(sizeof(FrostbiteCallback) == 0x18, "FrostbiteCallback layout");
