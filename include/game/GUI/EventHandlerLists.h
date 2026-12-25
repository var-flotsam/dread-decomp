#pragma once

// What spells base::global::CRntDictionary<u32, GUI::EventHandlerList*> as a member (GUI::CDisplayObject's
// event_handlers, at +0xb8): an event kind to the list of the Lua handlers registered for it. A member of it needs no
// more of the list than its name. The name is inferred: no reflection, RTTI or string names the 0x30-byte list
// fn_7100b1e1f4 makes (data/class_members.csv says what its use shows).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntDictionary.h"

namespace GUI {
class EventHandlerList;
}
