// CSamusHangMovementState::CParams unit: reports the hang state's transition to its target (+0x8): while the
// owner's (+0x30) part at +0x2b0 is flagged, the params with mode 3, otherwise the params with mode 1 carrying
// two values of the movement (+0x38); the transition id depends on a movement flag.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Vector3.h"
#include "game/ActionInsertRequest.h"
#include "game/CAbilityGhostAura.h"
#include "game/UnkMoveSpeedParams.h"
#include "game/UnkStateParams.h"
#include "game/UnkTU1455.h"
#include "game/UnkTU1730.h"
#include "game/UnkTU437.h"
#include "types.h"

struct UnkHangPart_l9a0984 {
    u8 pad_0x0[0x360];
    bool field_0x360;
};

struct UnkHangOwner_l9a0984 {
    u8 pad_0x0[0x2b0];
    UnkHangPart_l9a0984* field_0x2b0;
};

struct UnkHangMovement_l9a0984 {
    u8 pad_0x0[0x1d8];
    f32 field_0x1d8;
    u8 pad_0x1dc[4];
    f32 field_0x1e0;
    u8 pad_0x1e4[0x3a8 - 0x1e4];
    bool field_0x3a8;
    u8 pad_0x3a9[0x7e4 - 0x3a9];
    bool field_0x7e4;
};

struct UnkHangState_l9a0984 {
    void* vtable;
    UnkAirTarget_B71a6* target;  // 0x8
    u8 pad_0x10[0x20];
    UnkHangOwner_l9a0984* owner;         // 0x30
    UnkHangMovement_l9a0984* movement;   // 0x38
};

void fn_71009a0984(UnkHangState_l9a0984* self) {
    if (self->owner->field_0x2b0->field_0x360) {
        UnkStateParams params(g_unk_7101a23ca8 + 0x10);
        params.request.action = self->movement->field_0x3a8 ? 0x0460f1244a905997 : 0x443a2422329aff27;
        fn_710098ae04(self->target, reinterpret_cast<UnkAirRequest_B71a6*>(&params));
    } else {
        UnkMoveSpeedParams params(g_unk_7101a22ce8 + 0x10);
        params.request.time = g_action_blend_time_zero;
        params.request.action = self->movement->field_0x7e4 ? 0x2fbb52ce88cd9c73 : 0x519ba7a1e35e9102;
        params.mode = 1;
        params.speed.x = self->movement->field_0x1d8;
        params.speed.y = 0.0f;
        params.speed.z = self->movement->field_0x1e0;
        fn_710098ae04(self->target, reinterpret_cast<UnkAirRequest_B71a6*>(&params));
    }
}
