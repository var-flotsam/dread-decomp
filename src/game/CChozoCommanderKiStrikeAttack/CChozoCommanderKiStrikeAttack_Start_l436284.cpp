// CChozoCommanderKiStrikeAttack's unit: starts the attack. Plays the opening action on the owner, then on the
// actor it acts against picks the near or far strike by distance, records the phase and applies the settings'
// slow-motion entry if it has one. Names and layouts are placeholders.
#include "../../game_s2/UnkSpitSend.h"
#include "game/CCharacterMovement.h"
#include "game/UnkActor.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU2553.h"
#include "types.h"

using base::reflection::UnkReflTypeIdArg;

struct UnkKiStrikeSettings_l436284 {
    u8 pad_0x0[0x108];
    f32 field_0x108;
    f32 field_0x10c;
    char* field_0x110;
};

struct UnkKiStrikeAttack_l436284 {
    u8 pad_0x0[0x8];
    UnkActor* owner;
    u8 pad_0x10[0x40];
    UnkKiStrikeSettings_l436284* settings;  // 0x50
    u32 phase;                              // 0x58
};

f32 fn_71004367c0(UnkKiStrikeAttack_l436284* self);

static inline void SendAction(void* anim, u64 action, UnkReflTypeIdArg* mode, UnkReflTypeIdArg* mask) {
    mode->id = 0;
    mask->id = base::global::timeline::AllLayers().bits;
    CAnimationComponent_SendActionToTrack(anim, action, 0xf4061ff25a2163d6, mode, &g_action_blend_time_default,
                                          &g_anim_time_ref_start, mask);
}

void fn_7100436284(UnkKiStrikeAttack_l436284* self) {
    UnkReflTypeIdArg startMode, startMask;
    SendAction(self->owner->field_0x220, 0x74d64e5092edb3c4, &startMode, &startMask);

    void* anim = fn_7100d7c990(self->owner)->field_0x220;
    if (anim) {
        fn_7100977b20(fn_7100d7c990(self->owner)->field_0x1f8);
        f32 range = fn_7100977b20(fn_7100d7c990(self->owner)->field_0x1f8) + 1500.0f;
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

    UnkKiStrikeSettings_l436284* settings = self->settings;
    if (settings->field_0x110 && *settings->field_0x110)
        fn_7100df6d3c(g_unk_7101d47310, &settings->field_0x110, settings->field_0x108, settings->field_0x10c);
}
