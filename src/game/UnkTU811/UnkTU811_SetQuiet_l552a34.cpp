// UnkTU811 (CEmmyAIComponent): stores whether the target is inside the zone, refreshes the reach state, ramps
// sound channel 6 by it, and in phase 1 resets the kind of search (+0x29eec) when the target is outside.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/snd/UnkSoundMgr.h"
#include "game/UnkTU23.h"
#include "game/UnkTU811.h"
#include "game/UnkTU99.h"
#include "reflected/base/snd/CSoundSystemATK/CTunableSoundSystemATK.h"
#include "types.h"

struct UnkEmmyAI_l552a34 {
    u8 pad_0x0[0x14c35];
    bool field_0x14c35;
    u8 pad_0x14c36[0x27720 - 0x14c36];
    bool field_0x27720;
    u8 pad_0x27721[0x29eec - 0x27721];
    f32 field_0x29eec;
};
static_assert(__builtin_offsetof(UnkEmmyAI_l552a34, field_0x29eec) == 0x29eec, "layout");

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_7100552a34(UnkEmmyAI_l552a34* self, bool value, bool force) {
    if (!force && self->field_0x14c35 == value)
        return;
    self->field_0x14c35 = value;
    fn_7100544fb8(reinterpret_cast<UnkEmmyAI_l544fb8*>(self), force);
    PassEmmyBarrierStrIdToManager(reinterpret_cast<UnkEmmyAI2_b57a3*>(self));
    UnkSoundMgr* sound = g_unk_7101d4d820;
    const auto& tunable =
        reinterpret_cast<const base::snd::CSoundSystemATK::CTunableSoundSystemATK&>(g_tunable_sound_system_atk);
    f32 level = tunable.fSfxVolume;
    fn_71000fbe1c(reinterpret_cast<UnkRampTable*>(&sound->field_0x8), 6,
                  self->field_0x14c35 ? level : 0.0f, 0.5f);
    if (!self->field_0x14c35 && self->field_0x27720) {
        self->field_0x29eec = 0.0f;
        fn_7100540dd0(reinterpret_cast<char*>(self));
    }
}
