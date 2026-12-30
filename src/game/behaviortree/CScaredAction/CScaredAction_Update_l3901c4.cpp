// behaviortree::CScaredAction's unit (tools/tu_map.py unit 492): the update step. It steps the state (+0x30)
// through the scared animations, counts the time left to stay scared down, and returns 2 (running), 5 (done) or
// 6 (the scared track is lost).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../../game_s2/UnkSpitSend.h"
#include "base/reflection/UnkClassGetters.h"
#include "game/UnkAnimationComponent.h"
#include "types.h"

struct UnkScaredAI_l3901c4 {
    u8 pad_0x0[0x1128];
    f32 field_0x1128;
};

struct UnkScaredOwner_l3901c4 {
    u8 pad_0x0[0x220];
    UnkAnimationComponent* animation;
    u8 pad_0x228[0x18];
    UnkScaredAI_l3901c4* ai;
};

struct UnkScaredAction_l3901c4 {
    u8 pad_0x0[0x18];
    UnkScaredOwner_l3901c4* owner;
    u8 pad_0x20[0xc];
    f32 fMaxTimeScared;
    u32 state;
    f32 time_scared_left;
};

u32 fn_71003901c4(UnkScaredAction_l3901c4* self, f32 dt) {
    UnkScaredOwner_l3901c4* owner = self->owner;
    UnkAnimationComponent* animation = owner ? owner->animation : nullptr;
    UnkScaredAI_l3901c4* ai = owner ? owner->ai : nullptr;
    bool has_animation = animation != nullptr;
    if (has_animation && fn_710117b348(animation, fn_7100d2b3a8()))
        return 2;

    u32 result = 2;
    switch (self->state) {
        base::reflection::UnkReflTypeIdArg mode1;
        base::reflection::UnkReflTypeIdArg mask1;
        base::reflection::UnkReflTypeIdArg mode3;
        base::reflection::UnkReflTypeIdArg mask3;
        base::reflection::UnkReflTypeIdArg mode4;
        base::reflection::UnkReflTypeIdArg mask4;
    case 1:
        if (!has_animation)
            break;
        mode1.id = 0;
        mask1.id = base::global::timeline::AllLayers().bits;
        if (CAnimationComponent_SendActionToTrack(animation, 0x52f80cb359c52bef, 0xf4061ff25a2163d6, &mode1, &g_action_blend_time_default,
                          &g_anim_time_ref_start, &mask1))
            self->state = 2;
        break;
    case 4:
        if (ai) {
            const f32 value = ai->field_0x1128;
            if (has_animation && value < 0.5f) {
                mode4.id = 0;
                mask4.id = base::global::timeline::AllLayers().bits;
                if (CAnimationComponent_SendActionToTrack(animation, 0x14d8371df8520610, 0xf4061ff25a2163d6, &mode4, &g_action_blend_time_default,
                                  &g_anim_time_ref_start, &mask4)) {
                    self->state = 3;
                    self->time_scared_left = self->fMaxTimeScared;
                }
            }
        }
        break;
    case 3:
        if (ai && ai->field_0x1128 < 0.5f)
            self->time_scared_left = self->fMaxTimeScared;
        if (self->time_scared_left > 0.001f)
            self->time_scared_left -= dt;
        if (self->time_scared_left <= 0.001f) {
            self->time_scared_left = 0.0f;
            if (!has_animation)
                break;
            mode3.id = 0;
            mask3.id = base::global::timeline::AllLayers().bits;
            if (CAnimationComponent_SendActionToTrack(animation, 0x40cef973c887bdc4, 0xf4061ff25a2163d6, &mode3, &g_action_blend_time_default,
                              &g_anim_time_ref_start, &mask3))
                self->state = 4;
        }
        break;
    case 5:
        result = 5;
        break;
    }

    const u32 state = self->state;
    if (has_animation && state != 5 && !fn_710117b348(animation, fn_7100c49938()))
        result = 6;
    return result;
}
