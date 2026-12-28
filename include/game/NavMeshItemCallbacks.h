#pragma once

// What CNavMeshItemComponent tells and hears with (the names are inferred: no RTTI, reflected type or string names
// them).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/DeferredSet.h"
#include "types.h"

class CNavMeshItemComponent;

// The interface at +0x40 that the component adds to the list (+0x130) of each collider of its current stage and takes
// off again when the stage changes (fn_71009bfda8): it has no data, and the component's own functions fill its virtual
// table (the class's second one).
class NavMeshColliderListener {
public:
    virtual ~NavMeshColliderListener();
};
static_assert(sizeof(NavMeshColliderListener) == 0x8, "NavMeshColliderListener layout");

// A callback given the component (fn_71009c4aa0).
using NavMeshItemCallback = base::DeferredCallback<CNavMeshItemComponent*>;
