// CNailongAIComponent's unit: a message handler on top of the behavior-tree base's. The message's flag sets
// the model's colour and an animation switch; its clearing sends the class's mode-10 request and turns the
// switch off. Returns the base's answer.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../game_s2/UnkSpitSend.h"
#include "base/math/CVector4D.h"
#include "game/CAnimationComponent.h"
#include "game/CAttackComponent.h"
#include "game/CBehaviorTreeAIComponent.h"
#include "game/UnkActor.h"
#include "game/UnkTU127.h"
#include "game/UnkTU253.h"
#include "types.h"

using base::math::CVector4D;

struct UnkNailongKey_l621e8c;
__attribute__((visibility("hidden"))) extern UnkNailongKey_l621e8c g_unk_71726f7e58;

struct UnkNailongModelPart_l621e8c {
    u8 pad_0x0[0x138];
    void* field_0x138;
};

struct UnkNailongModel_l621e8c {
    u8 pad_0x0[0x50];
    UnkNailongModelPart_l621e8c* field_0x50;
};

struct UnkNailongState_l621e8c {
    s32 field_0x0;
    u8 pad_0x4[0xc];
    bool field_0x10;
};

struct UnkNailongAI_l621e8c {
    u8 pad_0x0[0x30];
    UnkActor* owner;
    u8 pad_0x38[0x148c8 - 0x38];
    UnkNailongState_l621e8c state;
};
static_assert(__builtin_offsetof(UnkNailongAI_l621e8c, state) == 0x148c8, "layout");

struct UnkNailongMessage_l621e8c {
    u8 pad_0x0[0x8];
    bool field_0x8;
};

u32 fn_7100621e8c(UnkNailongAI_l621e8c* self, UnkNailongMessage_l621e8c* msg) {
    UnkNailongState_l621e8c* state = &self->state;
    u32 result = fn_710036974c(reinterpret_cast<UnkSclawkAI_b44a2*>(self),
                               reinterpret_cast<UnkSclawkMessage_b44a2*>(msg));
    void* animation = self->owner->field_0x220;
    if (msg->field_0x8) {
        void* part = self->owner->field_0x278;
        if (part && fn_7101136308(part)) {
            state->field_0x10 = true;
            switch (state->field_0x0) {
            case 2:
                // One colour for both cases, declared before the later label.
                CVector4D colour;
                colour.x = 1.0f;
                colour.y = 1.0f;
                colour.z = 1.0f;
                colour.w = 1.0f;
                fn_71001c287c(static_cast<UnkNailongModel_l621e8c*>(self->owner->field_0x228)->field_0x50->field_0x138,
                              0, 1, &colour, 1);
                colour.w = 0.0f;
                fn_71001436f4(reinterpret_cast<UnkStruct_71001436f4*>(
                                  static_cast<UnkNailongModel_l621e8c*>(self->owner->field_0x228)->field_0x50),
                              1, &colour, 1);
                break;
            default: {
                UnkNailongModelPart_l621e8c* model =
                    static_cast<UnkNailongModel_l621e8c*>(self->owner->field_0x228)->field_0x50;
                colour.x = 0.0f;
                colour.y = 0.0f;
                colour.z = 0.0f;
                colour.w = 1.0f;
                fn_71001436f4(reinterpret_cast<UnkStruct_71001436f4*>(model), 0, &colour, 1);
                break;
            }
            }
        }
        if (animation)
            fn_710117abfc(animation, true, &g_unk_71726f7e58, 0xa8067db9aac6a143);
    } else {
        if (state->field_0x10) {
            state->field_0x10 = false;
            if (void* target = self->owner->field_0x220) {
                base::reflection::UnkReflTypeIdArg mode;
                mode.id = 10;
                base::reflection::UnkReflTypeIdArg mask;
                mask.id = base::global::timeline::AllLayers().bits;
                CAnimationComponent_SendActionToTrack(target, 0x6a83a50c8f7f1ee6, 0xf4061ff25a2163d6, &mode,
                                                      &g_action_blend_time_default, &g_anim_time_ref_start, &mask);
            }
        }
        fn_710117abfc(animation, false, &g_unk_71726f7e58, 0xa8067db9aac6a143);
    }
    return result;
}
