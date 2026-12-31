// CSamusGroundMovementState::CParams' unit (tools/tu_map.py): handles an event of kind 1 whose source
// is idle. While a CCharClassFloorSlideRunTurnTrack plays, the run-turn track id goes to the animation
// (fn_7101176690) or, in a request with flag bit 1, to the target (fn_710098ae04); otherwise the event is
// taken only while both the converting-to-morph-ball and climbing tracks play.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/ReflectedAttributes.h"
#include "game/CAbilityGhostAura.h"
#include "game/UnkActionSend.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkMoveSpeedParams.h"
#include "game/UnkTU1455.h"
#include "reflected/CCharClassFloorSlideRunTurnTrack.h"
#include "types.h"

struct UnkGroundOwner_l99 {
    u8 pad_0x0[0x220];
    UnkAnimationComponent* animation;  // 0x220
};

struct UnkGroundTargetMode_l99 {
    u8 pad_0x0[0x10];
    s32 mode;
};

struct UnkGroundTarget_l99 {
    u8 pad_0x0[0x10];
    UnkGroundTargetMode_l99* mode;  // 0x10
};

struct UnkGroundState_l99 {
    void* vtable;
    UnkGroundTarget_l99* target;  // 0x8
    u8 pad_0x10[0x20];
    UnkGroundOwner_l99* owner;  // 0x30
};

struct UnkGroundEventSourceState_l99d420 {
    u8 pad_0x0[0x14];
    s32 busy;
};

struct UnkGroundEventSource_l99d420 {
    u8 pad_0x0[0x10];
    UnkGroundEventSourceState_l99d420* state;  // 0x10
};

struct UnkGroundEvent_l99d420 {
    s32 kind;
    UnkGroundEventSource_l99d420* source;  // 0x8
};

bool fn_710099d420(UnkGroundState_l99* self, const UnkGroundEvent_l99d420* event) {
    if (!event->source || event->kind != 1 || event->source->state->busy != 0)
        return false;
    if (fn_710117b348(self->owner->animation, CCharClassFloorSlideRunTurnTrack::refl_GetClass())) {
        const u64 track = 0x4a900487a7d725b8;
        UnkGroundTargetMode_l99* mode = self->target->mode;
        if (mode && mode->mode == 2) {
            UnkSendAction(self->owner->animation, track, 0xf4061ff25a2163d6, 0, base::global::timeline::AllLayers().bits);
        } else {
            UnkMoveSpeedParams params(g_unk_7101a22d18 + 2);
            params.request.action = track;
            params.request.insertFlags.bits |= 2;
            fn_710098ae04(reinterpret_cast<UnkAirTarget_B71a6*>(self->target), reinterpret_cast<UnkAirRequest_B71a6*>(&params));
        }
        return true;
    }
    if (fn_710117b348(self->owner->animation, fn_7100cf2ae8()) && fn_710117b348(self->owner->animation, fn_7100cf25d8()))
        return true;
    return false;
}
