// CSamusGroundMovementState::CParams unit (tools/tu_map.py, unit 1462): the parkour fall. Lets the current
// CCharClassTweakParkourFallActionTrack fill in an action request, moves the aim by the aim component's value and plays
// the action, at once in state 2 and else through the state machine.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/ActionInsertRequest.h"
#include "game/CAbilityGhostAura.h"
#include "game/CAnimationComponent.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkParams_710032d684.h"
#include "game/UnkSamusGroundState_710099e714.h"
#include "game/UnkSplitInsertRequest.h"
#include "game/UnkTU1455.h"
#include "types.h"

using base::reflection::ReflectedObject;

struct UnkAimHolder_l992c0c;
void fn_71003529d4(UnkAimHolder_l992c0c* self, f32 value);

// The track a query finds; slot 0x18 fills in the request for its action.
struct UnkTrackResult_l99ee20 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18(UnkSplitInsertRequest* request);
};

struct UnkAimComponent_l99ee20 {
    u8 pad_0x0[0x94];
    f32 field_0x94;
};

static inline void MoveAim(UnkObject_71003529d4* holder) {
    ReflectedObject* component = holder->field_0x10;
    auto* aim = reinterpret_cast<UnkAimComponent_l99ee20*>(
        fn_710009d50c(component->refl_GetDynamicClass(), fn_7100359cb0()) ? component : nullptr);
    fn_71003529d4(reinterpret_cast<UnkAimHolder_l992c0c*>(holder), aim->field_0x94);
}

struct UnkGroundState_l99ee20;
void fn_710099ee20(UnkGroundState_l99ee20* ground_state) {
    auto* self = reinterpret_cast<UnkSamusGroundState_710099e714*>(ground_state);
    UnkSplitInsertRequest request = DefaultSplitInsertRequest();
    UnkTrackQuery query = {fn_7100d32a38(), nullptr, -1.0f};
    fn_710117b08c(self->owner->animation, &query);
    if (!query.result)
        return;
    reinterpret_cast<UnkTrackResult_l99ee20*>(query.result)->vf_0x18(&request);
    if (request.action != -1 && fn_710117ae38(self->owner->animation, request.action, false))
        request.insertFlags.bits |= 2;
    if (request.action == -1)
        return;

    MoveAim(self->owner->field_0x2b0);

    base::State* state = self->machine->current;
    if (state && state->id == 2) {
        CAnimationComponent_SendActionRequestRecordToTrack(
            reinterpret_cast<UnkStruct_7101176ea8*>(self->owner->animation),
            reinterpret_cast<const UnkRequest_7101176ea8*>(&request), 0xf4061ff25a2163d6);
        return;
    }
    UnkParams_710032d684 params(&g_unk_7101a22d18[2]);
    params.request = request;
    fn_710098ae04(reinterpret_cast<UnkAirTarget_B71a6*>(self->machine),
                  reinterpret_cast<UnkAirRequest_B71a6*>(&params));
}
