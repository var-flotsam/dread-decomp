#pragma once

// What CPickableItemComponent holds of the breakable vignettes in front of the item, and the callbacks told when an item
// is picked up.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/DeferredSet.h"
#include "base/global/CRntSmallDictionary.h"

class CActor;
class CPickableItemComponent;

// The actors of the vignettes, each with a callback in the set of its component that
// CBreakableVignetteComponent_DisableVignette (or the component's update) calls (fn_71009d2558 adds them, fn_71009d4b80
// takes one out). The name is inferred.
using VignetteCallbacks = base::global::CRntSmallDictionary<CActor*, base::DeferredCallback<CActor*>>;
