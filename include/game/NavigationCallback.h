#pragma once

// NavigationCallback (inferred name; no reflection type, RTTI or string names it): what a behaviour action has
// the navigation call when a request it made is over. The action keeps the pair and copies it into the request
// it hands CAINavigationComponent (fn_71006f4b0c; the pair is at the request's +0x20, whether it is set at +0x30).
#include "types.h"

struct NavigationCallback {
    void* context;                    // 0x0: the action, untyped by design
    void (*function)(void* context);  // 0x8
};
static_assert(sizeof(NavigationCallback) == 0x10, "NavigationCallback layout");
