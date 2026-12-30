// CSamusMovement's unit (tools/tu_map.py, unit 1501): plays the id table's action at +0x1d78 with no blend time, at once
// in state 2 and else through the state machine at +0x2cf8.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/ActionInsertRequest.h"
#include "game/CAbilityGhostAura.h"
#include "game/CAnimationComponent.h"
#include "game/UnkActor.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkParams_710032d684.h"
#include "game/UnkSplitInsertRequest.h"
#include "game/UnkTU1455.h"
#include "game/UnkTU1730.h"
#include "types.h"

// The params of class g_unk_7101a22d18 that ask for `request`.
static inline UnkParams_710032d684 ParamsFor(const UnkSplitInsertRequest& request) {
    UnkParams_710032d684 params(&g_unk_7101a22d18[2]);
    params.request = request;
    return params;
}

struct UnkMoveState_l9f07e8 {
    u8 pad_0x0[0x10];
    s32 id;  // 0x10
};

struct UnkMoveMachine_l9f07e8 {
    u8 pad_0x0[0x10];
    UnkMoveState_l9f07e8* current;  // 0x10

    void Request(const UnkParams_710032d684& params) {
        fn_710098ae04(reinterpret_cast<UnkAirTarget_B71a6*>(this),
                      reinterpret_cast<UnkAirRequest_B71a6*>(const_cast<UnkParams_710032d684*>(&params)));
    }
};

struct UnkSamusMovement_l9f07e8 {
    u8 pad_0x0[0x30];
    UnkActor* owner;  // 0x30
    u8 pad_0x38[0x2cf8 - 0x38];
    UnkMoveMachine_l9f07e8 machine;  // 0x2cf8
};
static_assert(__builtin_offsetof(UnkSamusMovement_l9f07e8, machine) == 0x2cf8, "layout");

void fn_71009f07e8(UnkSamusMovement_l9f07e8* self) {
    UnkSplitInsertRequest request = DefaultSplitInsertRequest();
    request.action = GameManagerIdTable().field_0x1d78.data->Key();
    request.time = g_action_blend_time_zero;
    request.insertFlags.bits |= 2;
    UnkMoveState_l9f07e8* state = self->machine.current;
    if (state && state->id == 2) {
        CAnimationComponent_SendActionRequestRecordToTrack(static_cast<UnkStruct_7101176ea8*>(self->owner->field_0x220),
                                                           reinterpret_cast<const UnkRequest_7101176ea8*>(&request),
                                                           0xf4061ff25a2163d6);
    } else {
        self->machine.Request(ParamsFor(request));
    }
}
