#pragma once

// GUI::Event (inferred name; no reflection type, RTTI or string names the class): what the GUI root hands from object to
// object (lua_bind::DispatchEvent sends one too). fn_710120235c builds one for an object from its kind, one of the 42
// names at 0x7101cb6fd8. Only the name is needed here: a composition that a script or another menu waits for has a set
// of callbacks (base/DeferredSet.h) that it calls with an event, or with none, when it closes (fn_7100af3364).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/DeferredSet.h"

namespace GUI {
struct Event;
}  // namespace GUI
