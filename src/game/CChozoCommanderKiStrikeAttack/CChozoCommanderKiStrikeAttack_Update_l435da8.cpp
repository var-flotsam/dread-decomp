// CChozoCommanderKiStrikeAttack's unit: per-frame update of the strike while its phase is 0. Resets the game
// manager's state, then, once the owner's track carries a modify-damage track, either finishes the opening
// action or keeps sending it.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../game_s2/UnkSpitSend.h"
#include "base/global/CStrId.h"
#include "base/reflection/UnkClassGetters.h"
#include "game/CAbilityEnergyWave.h"
#include "game/CChozoCommanderKiStrikeAttack.h"
#include "game/CChozoCommanderKiStrikeAttackLayout.h"
#include "game/UnkActor.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU2553.h"
#include "types.h"

using base::reflection::UnkReflTypeIdArg;

void fn_7100435da8(CChozoCommanderKiStrikeAttack* self) {
    self->active = true;
    if (self->phase != 0)
        return;

    fn_7100df31b8(g_unk_7101d47310, true, true, 2, g_empty_str_id, false);

    void* anim = OwnerActor(self)->field_0x220;
    UnkActor* target = fn_7100d7c990(OwnerActor(self));
    if (!anim || !target)
        return;

    UnkTrackQuery query;
    query.cls = fn_7100d217d8();
    query.result = nullptr;
    query.value = -1.0f;
    fn_710117b08c(static_cast<UnkAnimationComponent*>(OwnerActor(self)->field_0x220), &query);
    if (!query.result)
        return;

    if (self->started) {
        if (self->time >= self->strike_char_class->fMinTimeCharging)
            fn_7100436284(self);
        fn_7100436004(self);
        return;
    }

    if (target->field_0x2e0)
        fn_71002fe318(static_cast<CAbilityComponent*>(target->field_0x2e0));

    if (self->time < self->strike_char_class->fMinTimeCharging) {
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
        fn_7100436284(self);
    }
}
