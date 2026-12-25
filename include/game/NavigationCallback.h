#pragma once

// NavigationCallback (inferred name; no reflection type, RTTI or string names it): what a behaviour action has
// the navigation call when a request it made is over: at the end of the path it follows (fn_7100701560) or at the
// point it goes to (fn_7100702298). The action keeps the pair and copies it into the request it hands
// CAINavigationComponent (fn_71006f4b0c; the pair is at the request's +0x20, whether it is set at +0x30).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

class CEntity;

struct NavigationCallback {
    void* context;                                     // 0x0: the action, untyped by design
    void (*function)(void* context, CEntity* entity);  // 0x8: also given the entity that navigates
};
static_assert(sizeof(NavigationCallback) == 0x10, "NavigationCallback layout");
