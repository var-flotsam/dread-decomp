// CChozoRobotSoldierCannonShotAttack's unit: once (until g_unk_71726cb9c0 is set), restarts the owner's
// main track with a mode-2 send, samples its aim action's "DC_Shot" bone into g_unk_71726cb9c8 and sends the
// track's own action back at the time it had. Names and layouts are placeholders.
#include "../../game_s2/UnkSpitSend.h"
#include "base/math/Matrix44.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/AnimTime.h"
#include "game/CAnimationComponent.h"
#include "game/CChozoRobotSoldierCannonShotAttack.h"
#include "game/UnkActor.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkTU1730.h"
#include "types.h"

struct UnkAimAction_b8fb48;
struct UnkAimSamples_b8fb48;

void fn_7100b8fb48(UnkAimAction_b8fb48* self, const base::math::Matrix44* parent, const u64* bone, UnkAimSamples_b8fb48* out,
                   f32 start, f32 end, f32 step);

struct UnkCannonShotAnimation_l466fd8 {
    u8 pad_0x0[0x30];
    u64 hash;  // 0x30
};

struct UnkCannonShotTrack_l466fd8 {
    u8 pad_0x0[0x38];
    UnkCannonShotAnimation_l466fd8* animation;  // 0x38
};

struct UnkCannonShotAttack_l466fd8 {
    u8 pad_0x0[0x8];
    UnkActor* owner;  // 0x8
};

void fn_7100466fd8(UnkCannonShotAttack_l466fd8* self) {
    if (g_unk_71726cb9c0)
        return;
    void* animation = self->owner->field_0x220;
    if (!animation)
        return;
    const u64 track = 0xf4061ff25a2163d6;
    UnkCannonShotTrack_l466fd8* entry =
        static_cast<UnkCannonShotTrack_l466fd8*>(fn_7101177d2c(static_cast<UnkAnimationComponent*>(animation), track));
    if (!entry)
        return;
    f32 time = fn_7101177ea0(static_cast<UnkAnimationComponent*>(self->owner->field_0x220), track);
    void* restart = self->owner->field_0x220;
    base::reflection::UnkReflTypeIdArg mode, mask, mode2;
    mode.id = 2;
    mask.id = base::global::timeline::AllLayers().bits;
    CAnimationComponent_SendActionToTrack(restart, 0x285ddb446d6f5b9a, track, &mode, &g_action_blend_time_zero,
                                          &g_anim_time_ref_start, &mask);
    UnkTrackAction* action = fn_710070d500(CAnimationComponent_FindTrackByNameHash(self->owner->field_0x220, track));
    if (action && fn_710009d50c(action->vf_0x18(), fn_7100b8f4e8())) {
        g_unk_71726cb9c0 = true;
        const base::math::Matrix44* matrix = &fn_710002614c(reinterpret_cast<const base::math::Matrix44*>(self->owner->field_0x38));
        u64 bone = StringCrc64("DC_Shot", 7);
        fn_7100b8fb48(reinterpret_cast<UnkAimAction_b8fb48*>(action), matrix, &bone, &g_unk_71726cb9c8, -180.0f, 180.0f, 1.0f);
    }
    void* target = self->owner->field_0x220;
    u64 hash = entry->animation->hash;
    mode2.id = 2;
    AnimTimeRef at = {kAnimTimeAbsolute, kAnimTimeFrames, time};
    base::reflection::UnkReflTypeIdArg mask2;
    mask2.id = base::global::timeline::AllLayers().bits;
    CAnimationComponent_SendActionToTrack(target, hash, track, &mode2, &g_action_blend_time_zero, &at, &mask2);
}
