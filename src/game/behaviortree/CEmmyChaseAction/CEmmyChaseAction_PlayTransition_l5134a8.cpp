// behaviortree::CEmmyChaseAction's unit (tools/tu_map.py unit 801): when the owner's animation is in a
// CCharClassAllowChaseTransitionTrack, plays the action that track asks for and, once it is sent, clears the
// id property g_unk_71726debd8 of the blackboard's section.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../../game_s2/UnkSpitSend.h"
#include "base/global/CStrId.h"
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/UnkClassGetters.h"
#include "game/ActionInsertRequest.h"
#include "game/CAbilityShinespark.h"
#include "game/CAnimationComponent.h"
#include "game/CBlackboard.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkTrackRecord_ovb0082.h"
#include "game/UnkTypedValue.h"
#include "game/behaviortree/CBehavior.h"
#include "game/behaviortree/CEmmyChaseAction.h"
#include "types.h"

using base::global::CStrId;

struct UnkStruct_7101176ea8;
struct UnkRequest_7101176ea8;

struct UnkChaseAI_l5134a8 {
    u8 pad_0x0[0x1260];
    CBlackboard blackboard;  // 0x1260
};

struct UnkChaseOwner_l5134a8 {
    u8 pad_0x0[0x220];
    UnkAnimationComponent* animation;  // 0x220
    u8 pad_0x228[0x240 - 0x228];
    UnkChaseAI_l5134a8* ai;  // 0x240
};

struct UnkChaseAction_l5134a8 {
    u8 pad_0x0[0x18];
    UnkChaseOwner_l5134a8* owner;  // 0x18
};

// The typed value lives in the caller's frame for the whole function: the original gives it its own slot.
static inline void SetSectionId(CBlackboard* blackboard, const CStrId& section, UnkPropertyName* name, CStrId* value,
                                UnkTypedValue& v) {
    if (CBlackboard::CSection* s = fn_71010472e0(blackboard, section)) {
        if (!blackboard->field_0xe8) {
            v.type = base::reflection::ValueType<CStrId>();
            v.value = value;
            fn_7100332c80(s, name, &v);
        }
    }
}

void fn_71005134a8(UnkChaseAction_l5134a8* self) {
    UnkTypedValue v;
    if (!self->owner)
        return;
    UnkAnimationComponent* animation = self->owner->animation;
    UnkChaseAI_l5134a8* ai = self->owner->ai;
    if (!animation || !ai)
        return;

    UnkTrackQuery query = {fn_7100bf6348(), nullptr, -1.0f};
    bool found = fn_710117b08c(animation, &query);
    UnkTrackRecord_ovb0082* track = reinterpret_cast<UnkTrackRecord_ovb0082*>(query.result);
    if (!found || !track)
        return;

    ActionBlendTime time = ActionInsertRequest::DefaultTime();
    AnimTimeRef start = ActionInsertRequest::DefaultStart();
    u32 mask = base::global::timeline::AllLayers().bits;
    ActionInsertRequest request(-1, time, start, 2, mask);
    track->vf_0x18(&request);
    if (request.action == -1)
        request.action = fn_7101177ae8(animation, 0xf4061ff25a2163d6)->data->Key();
    if (CAnimationComponent_SendActionRequestRecordToTrack(
            reinterpret_cast<UnkStruct_7101176ea8*>(animation),
            reinterpret_cast<const UnkRequest_7101176ea8*>(&request), 0xf4061ff25a2163d6))
        SetSectionId(&ai->blackboard, g_unk_71726b7cb8, &g_unk_71726debd8, &CStrId::Empty(), v);
}
