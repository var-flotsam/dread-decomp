// UnkTU2702 (CAIComponent-like unit): sets the AI's mode, keeping the previous one, then on the owner's
// controller clears the animation of the previous mode (0x11/0x12/0x13) and plays the new one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CAnimationComponent.h"
#include "game/UnkAIJ_b0144.h"
#include "game/UnkShakernautId.h"
#include "types.h"

struct UnkShakernautCtrl_b53;
struct UnkActorTarget;

struct UnkModeOwner_l0ff6f4 {
    u8 pad_0x0[0x220];
    UnkShakernautCtrl_b53* ctrl;  // 0x220
};


void fn_71010ff6f4(UnkAIJ_b0144* self, u32 mode) {
    u32 previous = self->mode;
    self->mode = mode;
    self->previous = previous;
    UnkShakernautCtrl_b53* ctrl = self->owner->ctrl;
    if (!ctrl)
        return;
    UnkActorTarget* target = reinterpret_cast<UnkActorTarget*>(ctrl);

    switch (previous) {
    case 0: {
        fn_7101178e08(target, 0x11, false, false, -1.0f);
        UnkShakernautId_b53 off;
        off.value = 0x400;
        fn_71011785a8(ctrl, &off, true, false);
        break;
    }
    case 1: {
        fn_7101178e08(target, 0x12, false, false, -1.0f);
        UnkShakernautId_b53 off;
        off.value = 0x800;
        fn_71011785a8(ctrl, &off, true, false);
        break;
    }
    case 2: {
        fn_7101178e08(target, 0x13, false, false, -1.0f);
        UnkShakernautId_b53 off;
        off.value = 0x1000;
        fn_71011785a8(ctrl, &off, true, false);
        break;
    }
    }

    switch (self->mode) {
    case 0:
        fn_710117662c(target, 0x11, 1, false, false, -1.0f);
        UnkShakernautId_b53 onA;
        onA.value = 0x400;
        fn_7101178564(ctrl, &onA, true, false);
        break;
    case 1:
        fn_710117662c(target, 0x12, 1, false, false, -1.0f);
        UnkShakernautId_b53 onB;
        onB.value = 0x800;
        fn_7101178564(ctrl, &onB, true, false);
        break;
    case 2:
        fn_710117662c(target, 0x13, 1, false, false, -1.0f);
        UnkShakernautId_b53 onC;
        onC.value = 0x1000;
        fn_7101178564(ctrl, &onC, true, false);
        break;
    default:
        break;
    }
}
