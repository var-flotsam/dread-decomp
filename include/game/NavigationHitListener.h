#pragma once

// The registration of CAINavigationComponent for the hits of its actor's attack component, +0x258 (the name is
// inferred: no RTTI, reflected type or string names it), 0x20 bytes, the shape of MovementListener with a virtual
// table of its own (the original's object at 0x7101a6b780). CAINavigationComponent_RelinkOwnerListeners takes that
// component's weak handle (fn_71006f5630) and adds the registration to its list (fn_7101137c7c); fn_7101137c84 takes
// it off.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct WeakHandle;

class NavigationHitListener {
public:
    virtual ~NavigationHitListener();
    void* context;                                        // 0x8: the owner, untyped by design
    u32 (*callback)(void* context, const void* message);  // 0x10
    WeakHandle* component;                                // 0x18: the component listened to
};
static_assert(sizeof(NavigationHitListener) == 0x20, "NavigationHitListener layout");

// What the navigation manager (+0xb88 of the object at 0x71726af468) hands out for a component (fn_7100f1215c) and
// takes back (fn_7100f12a04): it points at the component's navigation states, the current one at +0x10 of them and
// all of them from +0x24 on. Not laid out here.
struct NavigationSlot;
