// Unit 2702 (hint CAIComponent): the subarea-change message handler. It stops the running attack and sends the
// owner the AI's drop track, unless a track of the attack keeps it.
// Inferred names, layouts and comments are unchecked unless marked.
#include "base/global/CStrId.h"
#include "base/math/CVectorOps.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflStatics.h"
#include "../../../src/game_s2/UnkSpitSend.h"
#include "game/CAIManager/CTunableAIManager.h"
#include "game/CAttackComponent.h"
#include "game/UnkActor.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkAttackComponent.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2702.h"
#include "game/UnkTUProperty.h"
#include "reflected/CCharClassAbortAttackOnSubareaChangeTrack.h"
#include "reflected/CCharClassKeepAttackOnSubareaChangeTrack.h"
#include "types.h"

using base::global::CStrId;

struct UnkAISettings_l111dc8 {
    u8 pad_0x0[0x4f0];
    bool enabled;  // 0x4f0
};

struct UnkAI_l111dc8 {
    u8 pad_0x0[0x30];
    UnkActor* owner;  // 0x30
    u8 pad_0x38[0x1610 - 0x38];
    UnkAISettings_l111dc8* settings;  // 0x1610

    // The track sent when the attack is dropped (vtable slot 0x6b0).
    CStrId vf_0x6b0() {
        return reinterpret_cast<CStrId (*)(UnkAI_l111dc8*)>((*reinterpret_cast<void***>(this))[0x6b0 / 8])(this);
    }
};

struct UnkMsg_l111dc8 {
    u8 pad_0x0[0x20];
    bool flag;  // 0x20
};

// The AI tunables: the distance from the player beyond which the attack is always dropped.
struct UnkAITunable_l111dc8 {
    u8 pad_0x0[0x34];
    f32 distance;  // 0x34
};

inline base::math::CVector3D Pos_l111dc8(const UnkActor* actor) {
    return {actor->field_0x44, actor->field_0x54, actor->field_0x64};
}

u32 fn_7101111dc8(UnkNailongAI_b46a2* ai, UnkNailongMsg_b46a2* message) {
    UnkAI_l111dc8* self = reinterpret_cast<UnkAI_l111dc8*>(ai);
    if (!reinterpret_cast<UnkMsg_l111dc8*>(message)->flag || !self->settings->enabled)
        return 0;
    if (!self->owner->field_0x278 || !fn_7101136308(self->owner->field_0x278))
        return 0;
    UnkActor* player = reinterpret_cast<UnkActor*>(fn_7100dec788(g_unk_7101d47310));
    if (!player)
        return 0;
    UnkAnimationComponent* animation = static_cast<UnkAnimationComponent*>(self->owner->field_0x220);
    if (!animation)
        return 0;
    UnkTrackQuery keep = {CCharClassKeepAttackOnSubareaChangeTrack::refl_GetClass(), nullptr, -1.0f};
    fn_710117b08c(animation, &keep);
    if (keep.result && fn_710117b348(animation, CCharClassKeepAttackOnSubareaChangeTrack::refl_GetClass()))
        return 0;
    base::math::CVector3D from = Pos_l111dc8(self->owner);
    base::math::CVector3D to = Pos_l111dc8(player);
    const UnkAITunable_l111dc8& tunable = reinterpret_cast<const UnkAITunable_l111dc8&>(g_tunable_ai_manager);
    if (!(base::math::DistanceSq(from, to) > tunable.distance * tunable.distance)) {
        UnkTrackQuery abort = {CCharClassAbortAttackOnSubareaChangeTrack::refl_GetClass(), nullptr, -1.0f};
        fn_710117b08c(animation, &abort);
        if (abort.result && !fn_710117b348(animation, CCharClassAbortAttackOnSubareaChangeTrack::refl_GetClass()))
            return 0;
    }
    self->owner->field_0x278->vf_0x178();
    CStrId track = self->vf_0x6b0();
    u64 hash = track.data->Key();
    base::reflection::UnkReflTypeIdArg mode;
    mode.id = 2;
    base::reflection::UnkReflTypeIdArg mask;
    mask.id = base::global::timeline::AllLayers().bits;
    CAnimationComponent_SendActionToTrack(animation, hash, 0xf4061ff25a2163d6, &mode, &g_action_blend_time_default,
                                          &g_anim_time_ref_start, &mask);
    return 0;
}
