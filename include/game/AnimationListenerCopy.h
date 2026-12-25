#pragma once

// The copy of an AnimationListener: the members one by one, the component's handle counted when there is one
// (the copy constructors of the attacks that hold a listener, CKraidBouncingCreaturesAttack's fn_71005f3ad4
// among them, have it inline).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/AnimationListener.h"
#include "game/WeakHandleRefCopy.h"

inline AnimationListener::AnimationListener(const AnimationListener& other)
    : context(other.context), callback(other.callback), component(other.component) {}
