// The CSamusFloorSlideMovementState::CParams unit: ends the floor slide in the way fn_7100995c28 picks.
// Plays the end-wall request (kind 2), the end request the end track fills in, or a plain action for kinds
// 1, 3 and 4, then sets the state to 3 and grows the body back.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../../game_s2/UnkSpitSend.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAnimationComponent.h"
#include "game/CMovementComponent.h"
#include "game/CSamusFloorSlideMovementState/CParams.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkTU1730.h"
#include "types.h"

struct UnkSlideDesc_l992c0c {
    u64 words[2];
};

struct UnkSlideBlend_l992c0c {
    u64 kind;
    u32 value;
};

struct UnkSlideRequest_l992c0c {
    s64 id;
    u64 desc[2];      // 0x8
    u64 blend_kind;   // 0x18
    u32 blend_value;  // 0x20
    u32 flags;        // 0x24
    u32 layers;       // 0x28
};

// The track that fills the request in.
struct UnkSlideTrack_l992c0c {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18(UnkSlideRequest_l992c0c* request);
};

struct UnkAimComponent_l992c0c {
    virtual const base::reflection::CType* vf_0x0();
    u8 pad_0x8[0x90];
    f32 field_0x98;
};

struct UnkAimHolder_l992c0c {
    u8 pad_0x0[0x10];
    UnkAimComponent_l992c0c* aim;  // 0x10
};

struct UnkSlideOwner_l992c0c {
    u8 pad_0x0[0x220];
    UnkAnimationComponent* animation;  // 0x220
    u8 pad_0x228[0x2b0 - 0x228];
    UnkAimHolder_l992c0c* aim_holder;  // 0x2b0
};

struct UnkFloorSlide_l992c0c {
    u8 pad_0x0[0x30];
    UnkSlideOwner_l992c0c* owner;     // 0x30
    UnkGroundPlayer_b52* movement;    // 0x38
    u8 pad_0x40[0x198 - 0x40];
    s32 state;  // 0x198
};

s32 fn_7100995c28(UnkFloorSlide_l992c0c* self, s32 arg);
void fn_71003529d4(UnkAimHolder_l992c0c* self, f32 value);

using base::reflection::UnkReflTypeIdArg;

bool fn_7100992c0c(UnkFloorSlide_l992c0c* self) {
    s32 kind = fn_7100995c28(self, 0);
    if (kind == 0)
        return false;
    bool grounded = fn_71010d1598(self->movement);
    if (kind != 4 && grounded)
        return false;

    UnkTrackQuery endQuery;
    endQuery.cls = fn_7100d30548();
    endQuery.result = nullptr;
    endQuery.value = -1.0f;
    fn_710117b08c(self->owner->animation, &endQuery);

    UnkSlideRequest_l992c0c request;
    if (kind == 2) {
        const UnkSlideDesc_l992c0c* desc = reinterpret_cast<const UnkSlideDesc_l992c0c*>(&g_action_blend_time_default);
        u64 desc0 = desc->words[0];
        u64 desc1 = desc->words[1];
        const UnkSlideBlend_l992c0c* blend = reinterpret_cast<const UnkSlideBlend_l992c0c*>(&g_anim_time_ref_start);
        u64 blendKind = blend->kind;
        u32 blendValue = blend->value;
        u32 mask = base::global::timeline::AllLayers().bits;
        request.id = 0x770c958aac787788;
        request.desc[0] = desc0;
        request.desc[1] = desc1;
        request.blend_kind = blendKind;
        request.blend_value = blendValue;
        request.flags = 0;
        request.layers = mask;

        UnkTrackQuery wallQuery;
        wallQuery.cls = fn_7100c5843c();
        wallQuery.result = nullptr;
        wallQuery.value = -1.0f;
        if (fn_710117b08c(self->owner->animation, &wallQuery))
            reinterpret_cast<UnkSlideTrack_l992c0c*>(wallQuery.result)->vf_0x18(&request);
        CAnimationComponent_SendActionRequestRecordToTrack(
            reinterpret_cast<UnkStruct_7101176ea8*>(self->owner->animation),
            reinterpret_cast<const UnkRequest_7101176ea8*>(&request), 0xf4061ff25a2163d6);
    } else if (endQuery.result) {
        const UnkSlideDesc_l992c0c* desc = reinterpret_cast<const UnkSlideDesc_l992c0c*>(&g_action_blend_time_default);
        u64 desc0 = desc->words[0];
        u64 desc1 = desc->words[1];
        const UnkSlideBlend_l992c0c* blend = reinterpret_cast<const UnkSlideBlend_l992c0c*>(&g_anim_time_ref_start);
        u64 blendKind = blend->kind;
        u32 blendValue = blend->value;
        u32 mask = base::global::timeline::AllLayers().bits;
        request.id = -1;
        request.desc[0] = desc0;
        request.desc[1] = desc1;
        request.blend_kind = blendKind;
        request.blend_value = blendValue;
        request.flags = 0;
        request.layers = mask;
        reinterpret_cast<UnkSlideTrack_l992c0c*>(endQuery.result)->vf_0x18(&request);
        CAnimationComponent_SendActionRequestRecordToTrack(
            reinterpret_cast<UnkStruct_7101176ea8*>(self->owner->animation),
            reinterpret_cast<const UnkRequest_7101176ea8*>(&request), 0xf4061ff25a2163d6);
    } else {
        switch (kind) {
            // Declared before the first case label: no lifetime markers, so each keeps a slot of its own.
            alignas(8) u32 aimMode;  // only the id word, in a slot of its own
            UnkReflTypeIdArg aimMask;
            UnkReflTypeIdArg groundMode, groundMask;
            UnkReflTypeIdArg airMode, airMask;
        case 4: {
            UnkAimHolder_l992c0c* holder = self->owner->aim_holder;
            UnkAimComponent_l992c0c* component = holder->aim;
            UnkAimComponent_l992c0c* aim =
                fn_710009d50c(component->vf_0x0(), fn_7100359cb0()) ? component : nullptr;
            fn_71003529d4(holder, aim->field_0x98);
            void* animation = self->owner->animation;
            aimMode = 0;
            aimMask.id = base::global::timeline::AllLayers().bits;
            CAnimationComponent_SendActionToTrack(animation, 0x7e576358670149f6, 0xf4061ff25a2163d6,
                                                  reinterpret_cast<UnkReflTypeIdArg*>(&aimMode),
                                                  &g_action_blend_time_default, &g_anim_time_ref_start, &aimMask);
            break;
        }
        case 1:
        case 3: {
            bool grounded = fn_71010d15b4(self->movement);
            void* animation = self->owner->animation;
            if (grounded) {
                groundMode.id = 0;
                groundMask.id = base::global::timeline::AllLayers().bits;
                CAnimationComponent_SendActionToTrack(animation, 0x025361d106e274d3, 0xf4061ff25a2163d6,
                                                      &groundMode, &g_action_blend_time_default, &g_anim_time_ref_start,
                                                      &groundMask);
            } else {
                airMode.id = 0;
                airMask.id = base::global::timeline::AllLayers().bits;
                CAnimationComponent_SendActionToTrack(animation, 0x426338fc090b4c5d, 0xf4061ff25a2163d6, &airMode,
                                                      &g_action_blend_time_default, &g_anim_time_ref_start, &airMask);
            }
            break;
        }
        }
    }

    self->state = 3;
    fn_7100992724(reinterpret_cast<UnkSlideState_ovb0004*>(self));
    return true;
}
