#pragma once

// What spells CCameraCtrl's on_possess and on_unpossess as members: a deferred set of callbacks
// (base/DeferredSet.h) each given the controller. Possessing (fn_71010ed98c) calls every
// callback of on_possess through fn_71010eea84 beside the script function named by sLuaCallbackOnPossess;
// unpossessing (fn_71010edd64) does the same with on_unpossess and sLuaCallbackOnUnPossess. The set holds
// pointers, so the callback type needs only its name here (base/UnkCloneHelpers.h defines it).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/DeferredSet.h"

class CCameraCtrl;

namespace base {
template <class Arg>
struct DeferredCallback;
}  // namespace base
