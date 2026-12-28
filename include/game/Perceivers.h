#pragma once

// What CPerceptionComponent makes its perceivers from (the names are inferred, after its
// CreatePerceiversFromCharClass). Neither class is reflected; only the slots the component's functions call are named.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <memory>

#include "base/global/CRntSmallDictionary.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "types.h"

// Something that watches for the actor; the game manager's list of its kind (slot 0x8) runs it.
class Perceiver;

// A perceiver of the definition: its name, and slot 0x10 to make one for a component.
class PerceiverDef;
