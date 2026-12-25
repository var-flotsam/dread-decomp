// CChozoCommanderKiStrikeAttack's unit: starts the attack. Plays the opening action on the owner, then on the
// actor it acts against picks the near or far strike by distance, records the phase and applies the settings'
// slow-motion entry if it has one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../game_s2/UnkSpitSend.h"
#include "game/CCharacterMovement.h"
#include "game/CChozoCommanderKiStrikeAttack.h"
#include "game/CChozoCommanderKiStrikeAttackLayout.h"
#include "game/UnkActor.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU2553.h"
#include "types.h"

using base::reflection::UnkReflTypeIdArg;

static inline void SendAction(void* anim, u64 action, UnkReflTypeIdArg* mode, UnkReflTypeIdArg* mask) {
    mode->id = 0;
    mask->id = base::global::timeline::AllLayers().bits;
    CAnimationComponent_SendActionToTrack(anim, action, 0xf4061ff25a2163d6, mode, &g_action_blend_time_default,
                                          &g_anim_time_ref_start, mask);
}

void fn_7100436284(CChozoCommanderKiStrikeAttack* self) {
    UnkReflTypeIdArg startMode, startMask;
    SendAction(OwnerActor(self)->field_0x220, 0x74d64e5092edb3c4, &startMode, &startMask);

    void* anim = fn_7100d7c990(OwnerActor(self))->field_0x220;
    if (anim) {
        fn_7100977b20(fn_7100d7c990(OwnerActor(self))->field_0x1f8);
        f32 range = fn_7100977b20(fn_7100d7c990(OwnerActor(self))->field_0x1f8) + 1500.0f;
        bool inRange = fn_71004367c0(self) < range;
        switch (static_cast<int>(inRange)) {
        case 1:
            UnkReflTypeIdArg nearMode;
            UnkReflTypeIdArg nearMask;
            SendAction(anim, 0x5ab74803d4335692, &nearMode, &nearMask);
            self->phase = 2;
            break;
        default:
            UnkReflTypeIdArg farMode;
            UnkReflTypeIdArg farMask;
            SendAction(anim, 0xf8e201310687ee5c, &farMode, &farMask);
            self->phase = 1;
            break;
        }
    } else {
        self->phase = 1;
    }

    CCharClassChozoCommanderKiStrikeAttack* settings = self->strike_char_class;
    if (settings->sSlomoFunction.data && *settings->sSlomoFunction.data)
        fn_7100df6d3c(g_unk_7101d47310, &settings->sSlomoFunction, settings->fSlomo, settings->fSlomotime);
}
