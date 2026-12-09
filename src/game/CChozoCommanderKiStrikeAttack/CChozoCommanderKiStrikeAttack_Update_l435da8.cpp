// CChozoCommanderKiStrikeAttack's unit: per-frame update of the strike while its phase is 0. Resets the game
// manager's state, then, once the owner's track carries a modify-damage track, either finishes the opening
// action or keeps sending it. Names and layouts are placeholders.
#include "../../game_s2/UnkSpitSend.h"
#include "base/global/CStrId.h"
#include "base/reflection/UnkClassGetters.h"
#include "game/CAbilityEnergyWave.h"
#include "game/UnkActor.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU2553.h"
#include "types.h"

using base::reflection::UnkReflTypeIdArg;

struct UnkKiStrikeSettings_l435da8 {
    u8 pad_0x0[0x100];
    f32 duration;  // 0x100
};

struct UnkKiStrikeAttack_l435da8 {
    u8 pad_0x0[0x8];
    UnkActor* owner;
    u8 pad_0x10[0x40];
    UnkKiStrikeSettings_l435da8* settings;  // 0x50
    u32 phase;                              // 0x58
    f32 time;                               // 0x5c
    bool started;                           // 0x60
    u8 pad_0x61[0x23];
    bool active;  // 0x84
};

struct UnkKiStrikeAttack_l436284;
void fn_7100436284(UnkKiStrikeAttack_l436284* self);
void fn_7100436004(UnkKiStrikeAttack_l435da8* self);

void fn_7100435da8(UnkKiStrikeAttack_l435da8* self) {
    self->active = true;
    if (self->phase != 0)
        return;

    fn_7100df31b8(g_unk_7101d47310, true, true, 2, g_empty_str_id, false);

    void* anim = self->owner->field_0x220;
    UnkActor* target = fn_7100d7c990(self->owner);
    if (!anim || !target)
        return;

    UnkTrackQuery query;
    query.cls = fn_7100d217d8();
    query.result = nullptr;
    query.value = -1.0f;
    fn_710117b08c(static_cast<UnkAnimationComponent*>(self->owner->field_0x220), &query);
    if (!query.result)
        return;

    if (self->started) {
        if (self->time >= self->settings->duration)
            fn_7100436284(reinterpret_cast<UnkKiStrikeAttack_l436284*>(self));
        fn_7100436004(self);
        return;
    }

    if (target->field_0x2e0)
        fn_71002fe318(static_cast<CAbilityComponent*>(target->field_0x2e0));

    if (self->time < self->settings->duration) {
        void* targetAnim = target->field_0x220;
        if (!targetAnim)
            return;
        UnkReflTypeIdArg mode;
        mode.id = 0;
        UnkReflTypeIdArg mask;
        mask.id = base::global::timeline::AllLayers().bits;
        self->started = CAnimationComponent_SendActionToTrack(targetAnim, 0x57366a41c336d32e, 0xf4061ff25a2163d6, &mode,
                                                              &g_action_blend_time_default, &g_anim_time_ref_start, &mask);
    } else {
        fn_7100436284(reinterpret_cast<UnkKiStrikeAttack_l436284*>(self));
    }
}
