// GUI::CHUD unit: appends an owned object to an array of owning pointers (base::global::CRntVector's
// EmplaceBack): the pointer is taken over and the moved-from slots destroy what they still hold
// through vtable slot 0x10.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "game/GUI/UnkHudOwnedPtr.h"
#include "types.h"

void fn_71011e7700(base::global::CRntVector<UnkHudOwnedPtr>* self, UnkHudOwnedPtr* value) {
    self->EmplaceBack(static_cast<UnkHudOwnedPtr&&>(*value));
}
