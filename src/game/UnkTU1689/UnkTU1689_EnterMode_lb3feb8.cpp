// GUI::CMapMenuController's unit (1689): enters a mode. When asked to come back to it, the mode is stored (+0x6f0)
// and entry 4 is shown first; otherwise the mode's own entry is shown. Either way the state machine at +0x918 is
// asked for the entry's state.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkUpdatedStateMachine.h"
#include "game/UnkTU1689.h"
#include "types.h"

struct UnkMapMenuStates_lb3feb8 : base::UnkUpdatedStateMachine<base::UnkUpdatedState, 4, 0x7fffffff> {
    static bool MustWait(bool valid, bool updating) { return !valid || updating; }

    // Asks for state `id`; a valid one is switched to now unless the machine is busy.
    void Request(u32 id) {
        pending = id;
        if (MustWait(id <= 4, busy))
            return;
        ApplyPending();
    }
};

struct UnkMapMenu_lb3feb8 {
    u8 pad_0x0[0x6f0];
    s32 mode;  // 0x6f0
    u8 pad_0x6f4[0x918 - 0x6f4];
    UnkMapMenuStates_lb3feb8 states;  // 0x918
};
static_assert(__builtin_offsetof(UnkMapMenu_lb3feb8, states) == 0x918, "layout");

static inline void ShowEntry(UnkMapMenu_lb3feb8* self, s32 entry) {
    fn_7100b3e5ac(reinterpret_cast<UnkMapMenuControllerClose*>(self), entry, 0);
    self->states.Request(entry);
}

void fn_7100b3feb8(UnkMapTimersController_b43a3* controller, s32 mode, bool come_back) {
    UnkMapMenu_lb3feb8* self = reinterpret_cast<UnkMapMenu_lb3feb8*>(controller);
    if (come_back) {
        self->mode = mode;
        ShowEntry(self, 4);
    } else {
        ShowEntry(self, mode);
    }
}
