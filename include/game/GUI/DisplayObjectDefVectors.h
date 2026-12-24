// Inferred names, layouts and comments are unchecked unless marked.
#pragma once

// What spells the reflected collections of a display object's definition as members (GUI::CDisplayObjectDef's lstpStates
// and lstpChildren): arrays of pointers to the definitions of its states and children. A member of either needs no more
// of the two classes than their names.
#include "base/global/CRntVector.h"

namespace GUI {
class CDisplayObjectDef;
class CDisplayObjectStateDef;
}  // namespace GUI
