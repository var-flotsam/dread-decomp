// Unit 2702: an AI component sends its owner's track the hash its target holds, unless the track is an attack
// track; returns whether the track accepted it.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../game_s2/UnkSpitSend.h"
#include "base/reflection/UnkClassGetters.h"
#include "game/UnkActor.h"
#include "game/UnkAnimationComponent.h"
#include "types.h"

struct UnkSendHashHolder_l10fbcc {
    u8 pad_0x0[0x30];
    u64 hash;
};

struct UnkSendTrack_l10fbcc {
    u8 pad_0x0[0x2b8];
    UnkSendHashHolder_l10fbcc* field_0x2b8;
};

struct UnkSendAI_l10fbcc {
    u8 pad_0x0[0x30];
    UnkActor* owner;  // 0x30
};

// UnkSpitSend with mode 1.
static inline bool SendMode_l10fbcc(void* target, u64 hash, u64 kind, u32 m) {
    base::reflection::UnkReflTypeIdArg mode;
    mode.id = m;
    base::reflection::UnkReflTypeIdArg mask;
    mask.id = base::global::timeline::AllLayers().bits;
    return CAnimationComponent_SendActionToTrack(target, hash, kind, &mode, &g_action_blend_time_default, &g_anim_time_ref_start, &mask);
}

bool fn_710110fbcc(UnkSendAI_l10fbcc* self) {
    UnkSendTrack_l10fbcc* track = static_cast<UnkSendTrack_l10fbcc*>(self->owner->field_0x220);
    if (!track || fn_710117b348(reinterpret_cast<UnkAnimationComponent*>(track), fn_7100ceda9c()))
        return false;
    track = static_cast<UnkSendTrack_l10fbcc*>(self->owner->field_0x220);
    if (!track)
        return false;
    return SendMode_l10fbcc(track, track->field_0x2b8->hash, 0xf4061ff25a2163d6, 1);
}
