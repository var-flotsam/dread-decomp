// CSamusFloorSlideMovementState (unit 1459): in mode 3, when the movement allows it, asks the movement
// for an action request and, if it names an action, requests the floor-slide state with it.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/ActionInsertRequest.h"
#include "game/CAbilityGhostAura.h"
#include "game/UnkParams_7101a22cb8.h"
#include "game/UnkSplitInsertRequest.h"
#include "game/UnkTU1455.h"
#include "game/UnkTU1501.h"
#include "types.h"

struct UnkMovement_l9b3df0;

struct UnkSlideState_l994394 {
    void* vtable;
    UnkAirTarget_B71a6* target;  // 0x8
    u8 pad_0x10[0x28];
    UnkMovement_l9b3df0* movement;  // 0x38
    u8 pad_0x40[0x158];
    s32 mode;  // 0x198
};
static_assert(__builtin_offsetof(UnkSlideState_l994394, mode) == 0x198, "layout");

struct UnkFloorSlide_l9931f4;

void fn_7100994394(UnkFloorSlide_l9931f4* slide) {
    UnkSlideState_l994394* self = reinterpret_cast<UnkSlideState_l994394*>(slide);
    if (self->mode == 3 && fn_71009ea3e4(reinterpret_cast<UnkSamusMovement*>(self->movement))) {
        UnkParams_7101a22cb8 params(reinterpret_cast<char*>(g_unk_7101a22d18) + 0x10);
        const ActionInsertRequest& request = fn_71009ed9bc(self->movement, false);
        params.request = reinterpret_cast<const UnkSplitInsertRequest&>(request);
        if (params.request.action != -1) {
            fn_710098ae04(self->target, reinterpret_cast<UnkAirRequest_B71a6*>(&params));
        }
    }
}
