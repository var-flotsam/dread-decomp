// CMorphBallMovement's unit (hint only): plays one of the two spider-ball "oil in" sounds, picked at
// random, through the owner's sound part with a set of sound parameters kept in a function-local static.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkAtExit.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CStrId.h"
#include "game/UnkTU2772.h"
#include "game/sound/UnkSoundDesc.h"
#include "base/snd/SoundHandle.h"
#include "types.h"
#include "game/UnkTU2523.h"

using base::global::CFilePathStrId;
using base::global::CStrId;

struct UnkEntityWithSound;
struct UnkStepBall_l946a9c;

struct UnkBallSoundOwner {
    u8 pad_0x0[0x30];
    UnkEntityWithSound* entity;
};

// Statics of this TU that aren't reconstructed: padding that puts the descriptors at
// their original offsets in the TU's merged globals (see layout_gap in gen_reflection.py).
namespace {
alignas(8) char unk_statics_0[0x68];
alignas(8) char unk_statics_1[0x68];
alignas(8) char unk_statics_2[0x68];
alignas(8) char unk_statics_3[0x70];
char unk_statics_anchor;
}  // namespace
// CLEANUP(steering): padding: the unit's unwritten 0x1a8 bytes of statics between the params' guard and the params
void refl_UnkStaticsUse_7100947780(void** out) {
    out[0] = unk_statics_0;
    out[1] = unk_statics_1;
    out[2] = unk_statics_2;
    out[3] = unk_statics_3;
    out[4] = &unk_statics_anchor;
}

// CLEANUP(steering): padding: the unit's unwritten 0x1a8 bytes of statics between the params' guard and the params
void fn_7100947780(UnkStepBall_l946a9c* ball) {
    UnkBallSoundOwner* self = reinterpret_cast<UnkBallSoundOwner*>(ball);
    static const CFilePathStrId s_in01("actors/morphball/spiderball_oil_in_01.wav", true);
    static const CFilePathStrId s_in02("actors/morphball/spiderball_oil_in_02.wav", true);
    static UnkSoundDesc s_params;
    s_params.kind.field_0x0 = 0;
    s_params.field_0x6d = true;
    s_params.field_0x38 = 0.55f;
    s_params.field_0x3c = 500.0f;
    s_params.field_0x40 = 50000.0f;
    s_params.field_0x44 = 1.0f;
    if (fn_71012395a0() & 1)
        s_params.path = s_in02;
    else
        s_params.path = s_in01;
    fn_7100d7c374(self->entity, &s_params, &g_empty_str_id, false, true, true);
}
