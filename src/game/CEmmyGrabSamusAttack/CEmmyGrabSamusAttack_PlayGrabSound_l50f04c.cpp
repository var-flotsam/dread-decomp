// CEmmyGrabSamusAttack's unit: plays the grab sound on the attack's owner from a description kept
// between calls, with other volume for a CEmmyProtoAIComponent.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CFilePathStrId.h"
#include "base/global/CStrId.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "base/snd/SoundHandle.h"
#include "game/UnkActor.h"
#include "game/UnkTU2523.h"
#include "game/sound/UnkSoundDesc.h"
#include "types.h"

using base::global::CFilePathStrId;

// Statics of this TU that aren't reconstructed: padding that puts the path, the guard and the
// description at their original offsets in the TU's merged globals.
namespace {
CFilePathStrId s_grab_sound asm("g_unk_71726de578");  // the grab sound's file
alignas(8) char unk_statics_0[0x8];
alignas(8) char unk_statics_1[0x8];
alignas(8) char unk_statics_2[0x8];
alignas(8) char unk_statics_3[0x8];
alignas(8) char unk_statics_4[0x8];
alignas(8) char unk_statics_5[0x8];
alignas(8) char unk_statics_6[0x8];
alignas(8) char unk_statics_7[0x8];
alignas(8) char unk_statics_8[0x8];
alignas(8) char unk_statics_9[0x8];
alignas(8) char unk_statics_10[0x8];
alignas(8) char unk_statics_11[0x8];
alignas(8) char unk_statics_12[0x8];
alignas(8) char unk_statics_13[0x8];
alignas(8) char unk_statics_14[0x8];
alignas(8) char unk_statics_15[0x8];
alignas(8) char unk_statics_16[0x8];
alignas(8) char unk_statics_17[0x8];
alignas(8) char unk_statics_18[0x28];
alignas(8) char unk_statics_19[0x70];
alignas(8) char unk_statics_20[0x70];
alignas(8) char unk_statics_21[0x70];
alignas(8) char unk_statics_22[0x70];
alignas(8) char unk_statics_23[0x70];
char unk_statics_anchor;
}  // namespace
// CLEANUP(steering): padding: the unit's statics between the grab sound's path and its description
void refl_UnkStaticsUse_710050f04c(void** out) {
    out[0] = unk_statics_0;
    out[1] = unk_statics_1;
    out[2] = unk_statics_2;
    out[3] = unk_statics_3;
    out[4] = unk_statics_4;
    out[5] = unk_statics_5;
    out[6] = unk_statics_6;
    out[7] = unk_statics_7;
    out[8] = unk_statics_8;
    out[9] = unk_statics_9;
    out[10] = unk_statics_10;
    out[11] = unk_statics_11;
    out[12] = unk_statics_12;
    out[13] = unk_statics_13;
    out[14] = unk_statics_14;
    out[15] = unk_statics_15;
    out[16] = unk_statics_16;
    out[17] = unk_statics_17;
    out[18] = unk_statics_18;
    out[19] = unk_statics_19;
    out[20] = unk_statics_20;
    out[21] = unk_statics_21;
    out[22] = unk_statics_22;
    out[23] = unk_statics_23;
    out[24] = &unk_statics_anchor;
}

struct UnkGrabFx4_b61;
// The same attack, as this function reads it.
struct UnkGrabSoundAttack_l50f04c {
    u8 pad_0x0[0x8];
    UnkActor* owner;  // 0x8
};

// CLEANUP(steering): padding: the unit's statics between the grab sound's path and its description
void fn_710050f04c(UnkGrabFx4_b61* self) {
    auto* attack = reinterpret_cast<UnkGrabSoundAttack_l50f04c*>(self);
    static UnkSoundDesc s_desc;
    s_desc.kind.field_0x0 = 0;
    s_desc.path = s_grab_sound;
    s_desc.field_0x6d = true;
    auto* ai = static_cast<base::reflection::ReflectedObject*>(attack->owner->field_0x240);
    s_desc.field_0x38 = ai && fn_710009d50c(ai->refl_GetDynamicClass(), fn_71004fa488()) ? 2.5f : 3.5f;
    s_desc.field_0x4c = 0.0f;
    fn_7100d7c374(reinterpret_cast<UnkEntityWithSound*>(attack->owner), &s_desc, &base::global::CStrId::Empty(), false,
                  true, true);
}
