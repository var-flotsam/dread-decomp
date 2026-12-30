// The switch objects of units 116, 133 and 134 of tools/tu_map.py (game/UnkSwitchObject.h): clearing
// the busy flag and applying the recorded state. State 0 switches on and state 1 off, as
// UnkSwitchSet does; state 2 becomes the state matching the object's current flag; any other
// state is left alone. Each unit's copy hands the flag through its own callee.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkCloneCalls.h"
#include "game/UnkSwitchObject.h"
#include "game/UnkSwitchObject_7100140e4c.h"
#include "game/UnkTU275.h"
#include "game/UnkTU284.h"
#include "game/UnkTU285.h"
#include "types.h"

struct UnkSwitchObject116_b43;

template <auto Hand, class Self>
static inline void ApplyPending(Self* self) {
    self->field_0x240 = false;
    switch (self->field_0x244) {
    case 0:
        UnkSwitchSet<Hand>(self, true);
        break;
    case 1:
        UnkSwitchSet<Hand>(self, false);
        break;
    case 2:
        self->field_0x244 = !self->field_0x121;
        break;
    }
}

void fn_7100141724(UnkSwitchObject116_b43* self) {
    ApplyPending<fn_71001f7388>(reinterpret_cast<UnkSwitchObject_7100140e4c*>(self));
}
void fn_710014677c(UnkSwitchObject* self) { ApplyPending<fn_7100208004>(self); }
void fn_71001473c8(UnkSwitchObject* self) { ApplyPending<fn_7100208bb4>(self); }
