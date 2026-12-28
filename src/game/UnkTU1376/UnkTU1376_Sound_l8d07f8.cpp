// UnkTU1376 (the door unit; CDoorLifeComponent is a hint): when either state at +0x654 or +0x658 is 1,
// plays the unit's door sound on the owner from a shared description.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CFilePathStrId.h"
#include "base/global/CStrId.h"
#include "base/snd/SoundHandle.h"
#include "game/UnkTU1376.h"
#include "game/UnkTU2523.h"
#include "game/sound/UnkSoundDesc.h"
#include "types.h"

using base::global::CFilePathStrId;

// The unit's sound path (set by the unit's static initialiser).
static CFilePathStrId g_unk_7172731730;

struct UnkDoorLife_l8d07f8 {
    u8 pad_0x0[0x30];
    UnkEntityWithSound* owner;  // 0x30
    u8 pad_0x38[0x654 - 0x38];
    s32 field_0x654;
    s32 field_0x658;
};

// Statics of this TU that aren't reconstructed: padding that puts the descriptors at
// their original offsets in the TU's merged globals (see layout_gap in gen_reflection.py).
namespace {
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
alignas(8) char unk_statics_18[0x8];
alignas(8) char unk_statics_19[0x8];
alignas(8) char unk_statics_20[0x8];
alignas(8) char unk_statics_21[0x8];
alignas(8) char unk_statics_22[0x8];
alignas(8) char unk_statics_23[0x8];
alignas(8) char unk_statics_24[0x8];
alignas(8) char unk_statics_25[0x8];
alignas(8) char unk_statics_26[0x8];
alignas(8) char unk_statics_27[0x8];
alignas(8) char unk_statics_28[0x8];
alignas(8) char unk_statics_29[0x8];
alignas(8) char unk_statics_30[0x8];
alignas(8) char unk_statics_31[0x68];
alignas(8) char unk_statics_32[0x68];
alignas(8) char unk_statics_33[0x68];
alignas(8) char unk_statics_34[0x68];
alignas(8) char unk_statics_35[0x68];
alignas(8) char unk_statics_36[0x48];
char unk_statics_anchor;
}  // namespace
// CLEANUP(steering): padding: the unit's unwritten statics between the sound path, the guard and the description
void refl_UnkStaticsUse_71008d07f8(void** out) {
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
    out[24] = unk_statics_24;
    out[25] = unk_statics_25;
    out[26] = unk_statics_26;
    out[27] = unk_statics_27;
    out[28] = unk_statics_28;
    out[29] = unk_statics_29;
    out[30] = unk_statics_30;
    out[31] = unk_statics_31;
    out[32] = unk_statics_32;
    out[33] = unk_statics_33;
    out[34] = unk_statics_34;
    out[35] = unk_statics_35;
    out[36] = unk_statics_36;
    out[37] = &unk_statics_anchor;
}

// CLEANUP(steering): padding: the unit's unwritten statics between the sound path, the guard and the description
void fn_71008d07f8(UnkDoorLife_l8d0250* door) {
    UnkDoorLife_l8d07f8* self = reinterpret_cast<UnkDoorLife_l8d07f8*>(door);
    if (self->field_0x654 != 1 && self->field_0x658 != 1)
        return;
    static UnkSoundDesc s_desc;
    s_desc.kind.field_0x0 = 0;
    s_desc.path = g_unk_7172731730;
    s_desc.field_0x38 = 1.0f;
    s_desc.field_0x3c = 300.0f;
    s_desc.field_0x40 = 1000.0f;
    s_desc.field_0x44 = 1.4f;
    s_desc.field_0x6c = true;
    s_desc.field_0x6d = true;
    fn_7100d7c374(self->owner, &s_desc, &g_empty_str_id, false, true, true);
}
