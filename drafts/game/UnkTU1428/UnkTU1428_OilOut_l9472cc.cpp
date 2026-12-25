// CMorphBallMovement's unit (hint only): plays one of the two spider-ball "oil out" sounds, picked at
// random, on the owner, with sound settings kept in a function-local static.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <stdlib.h>

#include "base/global/CFilePathStrId.h"
#include "base/global/CStrId.h"
#include "base/snd/SoundHandle.h"
#include "game/UnkTU2523.h"
#include "game/sound/UnkSoundDesc.h"
#include "types.h"

using base::global::CFilePathStrId;

struct UnkBallSoundSelf_l9472cc {
    u8 pad_0x0[0x30];
    UnkEntityWithSound* owner;
};

// Statics of this TU that aren't reconstructed: padding that puts the sound settings at their
// original offset in the TU's merged globals.
namespace {
alignas(8) char unk_statics_0[0x68];
alignas(8) char unk_statics_1[0x68];
alignas(8) char unk_statics_2[0x60];
alignas(8) char unk_statics_3[0x60];
alignas(8) char unk_statics_4[0x60];
char unk_statics_anchor;
}  // namespace
void refl_UnkStaticsUse_71009472cc(void** out) {
    out[0] = unk_statics_0;
    out[1] = unk_statics_1;
    out[2] = unk_statics_2;
    out[3] = unk_statics_3;
    out[4] = unk_statics_4;
    out[5] = &unk_statics_anchor;
}

// CLEANUP(steering): padding: the unit's other statics between the path ids and the sound settings
void fn_71009472cc(UnkBallSoundSelf_l9472cc* self) {
    static UnkSoundDesc s_params asm("g_unk_7172739748");
    s_params.kind.field_0x0 = 0;
    s_params.field_0x6d = true;
    s_params.field_0x38 = 0.65f;
    s_params.field_0x3c = 500.0f;
    s_params.field_0x40 = 50000.0f;
    s_params.field_0x44 = 1.3f;
    static const CFilePathStrId s_out01 asm("g_unk_7172739538")("actors/morphball/spiderball_oil_out_01.wav", true);
    static const CFilePathStrId s_out02 asm("g_unk_7172739548")("actors/morphball/spiderball_oil_out_02.wav", true);
    if (rand() & 1)
        s_params.path = s_out02;
    else
        s_params.path = s_out01;
    fn_7100d7c374(self->owner, &s_params, &base::global::CStrId::Empty(), false, true, true);
}
