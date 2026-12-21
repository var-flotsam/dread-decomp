// GUI::CMapMenuController's unit (1689): enters a mode. With bit 0 of the flags set the mode is stored
// (+0x6f0) and the controller moves to entry 4; otherwise it moves to the mode itself. Either way the state
// machine at +0x918 is asked for that state. Names and layouts are placeholders.
#include "../../../src/game/UnkSmRequest_A5_b73.h"
#include "game/UnkTU1689.h"
#include "types.h"

struct UnkMapTimersController_b43a3;

struct UnkMapModeController_lb3feb8 {
    u8 pad_0x0[0x6f0];
    s32 mode;  // 0x6f0
    u8 pad_0x6f4[0x918 - 0x6f4];
    UnkSmMachine_A5_b73 machine;  // 0x918
};
static_assert(__builtin_offsetof(UnkMapModeController_lb3feb8, machine) == 0x918, "layout");

static inline void ShowEntry_lb3feb8(UnkMapModeController_lb3feb8* self, s32 entry) {
    fn_7100b3e5ac(reinterpret_cast<UnkMapMenuControllerClose*>(self), entry, 0);
    RequestState_A5_b73<4, 0x7fffffff>(&self->machine, entry);
}

void fn_7100b3feb8(UnkMapTimersController_b43a3* controller, s32 mode, u32 flags) {
    UnkMapModeController_lb3feb8* self = reinterpret_cast<UnkMapModeController_lb3feb8*>(controller);
    if (flags & 1) {
        self->mode = mode;
        ShowEntry_lb3feb8(self, 4);
    } else {
        ShowEntry_lb3feb8(self, mode);
    }
}
