// Inferred names, layouts and comments are unchecked unless marked.
#pragma once

// What spells the reflected collection base::global::CPooledList<GUI::CDisplayObject*> as a member
// (GUI::CDisplayObjectContainer's lstChildren, at +0x1c0): the container's children. A member of it needs no
// more of GUI::CDisplayObject than its name (reflected/GUI/CDisplayObject.h lays the class out).
#include "base/global/CPooledList.h"

namespace GUI {
class CDisplayObject;
}
