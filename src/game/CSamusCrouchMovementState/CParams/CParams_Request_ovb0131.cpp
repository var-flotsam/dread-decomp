// In the CSamusCrouchMovementState::CParams unit (tools/tu_map.py unit 1457): fn_7100990e14 passes the target
// at +0x8 a default request (fn_710098ae04): the reflected params base holding an unset action insert request
// (no action, the default time and start, the mask of all timeline layers), then the derived part (vtable
// g_unk_7101a22d18) with 3 and zeros, as fn_71009a9434
// (src/game/CSamusMagnetGloveMovementState/CParams/CParams_Fall_ovb0082.cpp).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CAbilityGhostAura.h"
#include "game/UnkStateParams.h"
#include "game/UnkTU1455.h"
#include "types.h"

struct UnkAirTarget_B71a6;
struct UnkAirRequest_B71a6;

struct UnkCrouchState_ovb0131 {
    u8 unk_0x0[0x8];
    UnkAirTarget_B71a6* target;  // 0x8
};

void fn_7100990e14(UnkCrouchState_ovb0131* self) {
    UnkStateParams req(g_unk_7101a22d18 + 2);
    fn_710098ae04(self->target, reinterpret_cast<UnkAirRequest_B71a6*>(&req));
}
