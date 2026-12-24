// Inferred names, layouts and comments are unchecked unless marked.
#pragma once

// The copy of an AnimationListener: the members one by one, the component's handle counted when there is one
// (the copy constructors of the attacks that hold a listener, CKraidBouncingCreaturesAttack's fn_71005f3ad4
// among them, have it inline).
#include "game/AnimationListener.h"
#include "game/WeakHandleRefCopy.h"

inline AnimationListener::AnimationListener(const AnimationListener& other)
    : context(other.context), callback(other.callback), component(other.component) {}
