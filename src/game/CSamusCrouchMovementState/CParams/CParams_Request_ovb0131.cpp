// In the CSamusCrouchMovementState::CParams unit (tools/tu_map.py unit 1457): fn_7100990e14 passes the target
// at +0x8 a default request (fn_710098ae04): the reflected params base holding an unset action insert request
// (no action, the default time and start, the mask of all timeline layers), then the derived part (vtable
// g_unk_7101a22d18) with 3 and zeros, as fn_71009a9434
// (src/game/CSamusMagnetGloveMovementState/CParams/CParams_Fall_ovb0082.cpp).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/ReflectedAttributes.h"
#include "game/ActionInsertRequest.h"
#include "game/CAbilityGhostAura.h"
#include "game/UnkTU1455.h"
#include "game/UnkTU1730.h"
#include "types.h"

struct UnkAirTarget_B71a6;
struct UnkAirRequest_B71a6;

// The default request: no action, the default time and start, no insert flags and the mask of all timeline
// layers.
static inline ActionInsertRequest DefaultRequest_ovb0131() {
    return ActionInsertRequest(ActionInsertRequest::DefaultTime(), ActionInsertRequest::DefaultStart(),
                               base::global::timeline::AllLayers().bits);
}

struct UnkCrouchParamsVtable_ovb0131 {
    void* vtable;
    UnkCrouchParamsVtable_ovb0131() { vtable = g_unk_7101a22cb8 + 2; }
};

struct UnkCrouchRequest_ovb0131 : UnkCrouchParamsVtable_ovb0131 {
    ActionInsertRequest params = DefaultRequest_ovb0131();  // 0x8
    u32 field_0x38;
    u32 field_0x3c;
    u32 field_0x40;
    u32 field_0x44;

    UnkCrouchRequest_ovb0131() {
        field_0x38 = 3;
        __builtin_memset(&field_0x3c, 0, 8);
        field_0x44 = 0;
        vtable = g_unk_7101a22d18 + 2;
    }
};

struct UnkCrouchState_ovb0131 {
    u8 unk_0x0[0x8];
    UnkAirTarget_B71a6* target;  // 0x8
};

void fn_7100990e14(UnkCrouchState_ovb0131* self) {
    UnkCrouchRequest_ovb0131 req;
    fn_710098ae04(self->target, reinterpret_cast<UnkAirRequest_B71a6*>(&req));
}
