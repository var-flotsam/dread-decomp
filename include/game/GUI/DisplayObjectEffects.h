#pragma once

// What spells base::FixedVector<GUI::DisplayObjectEffect*, 3> as a member (GUI::CDisplayObject's effects, at
// +0x100): the effects a display object owns and updates each step, the blink and fade effects. A member of it needs
// no more of their base class than its name. The name is inferred: no reflection, RTTI or string names the classes
// fn_710120280c and fn_7101202d1c make (data/class_members.csv says what their use shows).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/FixedVector.h"

namespace GUI {
class DisplayObjectEffect;
}
