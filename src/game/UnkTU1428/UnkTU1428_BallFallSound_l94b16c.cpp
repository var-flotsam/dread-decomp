// CMorphBallMovement's unit (hint only): when the ball is not already falling, starts the fall timer and plays one of the two
// "mball_fall" sounds, picked at random, through the owner's sound part with a set of sound parameters kept in a function-local static.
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

struct UnkBallFallOwner {
    u8 pad_0x0[0x30];
    UnkEntityWithSound* entity;
    u8 pad_0x38[0x7e4 - 0x38];
    bool field_0x7e4;
    u8 pad_0x7e5[0x2620 - 0x7e5];
    f32 field_0x2620;
};

// Statics of this TU that aren't reconstructed: padding that puts the sound parameters at
// their original offset.
namespace {
alignas(8) char unk_statics_0[0x58];
alignas(8) char unk_statics_1[0x58];
alignas(8) char unk_statics_2[0x58];
alignas(8) char unk_statics_3[0x58];
char unk_statics_anchor;
}  // namespace
// CLEANUP(steering): padding: the unit's unwritten statics between the guards and the sound parameters
void refl_UnkStaticsUse_710094b16c(void** out) {
    out[0] = unk_statics_0;
    out[1] = unk_statics_1;
    out[2] = unk_statics_2;
    out[3] = unk_statics_3;
    out[4] = &unk_statics_anchor;
}

// CLEANUP(steering): padding: the unit's unwritten statics between the guards and the sound parameters
void fn_710094b16c(UnkBallFallOwner* self) {
    static const CFilePathStrId s_fall02("actors/morphball/mball_fall_02.wav", true);
    static const CFilePathStrId s_fall01("actors/morphball/mball_fall_01.wav", true);
    if (self->field_0x7e4 || !(self->field_0x2620 <= 0.0f))
        return;
    self->field_0x2620 = 0.35f;
    static UnkSoundDesc s_params;
    s_params.kind.field_0x0 = 0;
    s_params.field_0x6d = true;
    s_params.field_0x38 = 0.35f;
    s_params.field_0x3c = 500.0f;
    s_params.field_0x40 = 50000.0f;
    s_params.field_0x44 = 1.0f;
    if (fn_71012395a0() & 1)
        s_params.path = s_fall02;
    else
        s_params.path = s_fall01;
    fn_7100d7c374(self->entity, &s_params, &g_empty_str_id, false, true, true);
}
