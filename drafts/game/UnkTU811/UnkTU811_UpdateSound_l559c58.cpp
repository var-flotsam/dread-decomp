// UnkTU811 (CEmmyAIComponent): keeps the E.M.M.I.'s sound in step with its state's settings: stops it when it
// should not play, and otherwise sets up the shared sound description while nothing plays.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CFilePathStrId.h"
#include "base/global/CStrId.h"
#include "base/snd/SoundHandle.h"
#include "game/UnkEmmyStateAI_b0193.h"
#include "game/UnkTU101.h"
#include "game/UnkTU2523.h"
#include "game/sound/UnkSoundDesc.h"
#include "types.h"

using base::global::CFilePathStrId;

// Statics of this TU that aren't reconstructed: padding that puts the path, the guard and the
// description at their original offsets in the TU's merged globals.
namespace {
CFilePathStrId s_sound_path asm("g_unk_71726e2038");  // the sound's file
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
alignas(8) char unk_statics_31[0x8];
alignas(8) char unk_statics_32[0x8];
alignas(8) char unk_statics_33[0x8];
alignas(8) char unk_statics_34[0x8];
alignas(8) char unk_statics_35[0x8];
alignas(8) char unk_statics_36[0x8];
alignas(8) char unk_statics_37[0x8];
alignas(8) char unk_statics_38[0x8];
alignas(8) char unk_statics_39[0x8];
alignas(8) char unk_statics_40[0x8];
alignas(8) char unk_statics_41[0x8];
alignas(8) char unk_statics_42[0x8];
alignas(8) char unk_statics_43[0x8];
alignas(8) char unk_statics_44[0x8];
alignas(8) char unk_statics_45[0x8];
alignas(8) char unk_statics_46[0x8];
alignas(8) char unk_statics_47[0x8];
alignas(8) char unk_statics_48[0x8];
alignas(8) char unk_statics_49[0x8];
alignas(8) char unk_statics_50[0x8];
alignas(8) char unk_statics_51[0x8];
alignas(8) char unk_statics_52[0x8];
alignas(8) char unk_statics_53[0x8];
alignas(8) char unk_statics_54[0x8];
alignas(8) char unk_statics_55[0x8];
alignas(8) char unk_statics_56[0x8];
alignas(8) char unk_statics_57[0x8];
alignas(8) char unk_statics_58[0x8];
alignas(8) char unk_statics_59[0x8];
alignas(8) char unk_statics_60[0x8];
alignas(8) char unk_statics_61[0x8];
alignas(8) char unk_statics_62[0x8];
alignas(8) char unk_statics_63[0x8];
alignas(8) char unk_statics_64[0x8];
alignas(8) char unk_statics_65[0x8];
alignas(8) char unk_statics_66[0x8];
alignas(8) char unk_statics_67[0x8];
alignas(8) char unk_statics_68[0x8];
alignas(8) char unk_statics_69[0x8];
alignas(8) char unk_statics_70[0x8];
alignas(8) char unk_statics_71[0x8];
alignas(8) char unk_statics_72[0x8];
alignas(8) char unk_statics_73[0x8];
alignas(8) char unk_statics_74[0x8];
alignas(8) char unk_statics_75[0x8];
alignas(8) char unk_statics_76[0x8];
alignas(8) char unk_statics_77[0x8];
alignas(8) char unk_statics_78[0x8];
alignas(8) char unk_statics_79[0x8];
alignas(8) char unk_statics_80[0x8];
alignas(8) char unk_statics_81[0x8];
alignas(8) char unk_statics_82[0x8];
alignas(8) char unk_statics_83[0x8];
alignas(8) char unk_statics_84[0x8];
alignas(8) char unk_statics_85[0x8];
alignas(8) char unk_statics_86[0x28];
alignas(8) char unk_statics_87[0x70];
alignas(8) char unk_statics_88[0x70];
char unk_statics_anchor;
}  // namespace
void refl_UnkStaticsUse_7100559c58(void** out) {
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
    out[37] = unk_statics_37;
    out[38] = unk_statics_38;
    out[39] = unk_statics_39;
    out[40] = unk_statics_40;
    out[41] = unk_statics_41;
    out[42] = unk_statics_42;
    out[43] = unk_statics_43;
    out[44] = unk_statics_44;
    out[45] = unk_statics_45;
    out[46] = unk_statics_46;
    out[47] = unk_statics_47;
    out[48] = unk_statics_48;
    out[49] = unk_statics_49;
    out[50] = unk_statics_50;
    out[51] = unk_statics_51;
    out[52] = unk_statics_52;
    out[53] = unk_statics_53;
    out[54] = unk_statics_54;
    out[55] = unk_statics_55;
    out[56] = unk_statics_56;
    out[57] = unk_statics_57;
    out[58] = unk_statics_58;
    out[59] = unk_statics_59;
    out[60] = unk_statics_60;
    out[61] = unk_statics_61;
    out[62] = unk_statics_62;
    out[63] = unk_statics_63;
    out[64] = unk_statics_64;
    out[65] = unk_statics_65;
    out[66] = unk_statics_66;
    out[67] = unk_statics_67;
    out[68] = unk_statics_68;
    out[69] = unk_statics_69;
    out[70] = unk_statics_70;
    out[71] = unk_statics_71;
    out[72] = unk_statics_72;
    out[73] = unk_statics_73;
    out[74] = unk_statics_74;
    out[75] = unk_statics_75;
    out[76] = unk_statics_76;
    out[77] = unk_statics_77;
    out[78] = unk_statics_78;
    out[79] = unk_statics_79;
    out[80] = unk_statics_80;
    out[81] = unk_statics_81;
    out[82] = unk_statics_82;
    out[83] = unk_statics_83;
    out[84] = unk_statics_84;
    out[85] = unk_statics_85;
    out[86] = unk_statics_86;
    out[87] = unk_statics_87;
    out[88] = unk_statics_88;
    out[89] = &unk_statics_anchor;
}

// The handle's view of the reference block.
struct UnkSoundRefView_l559c58 {
    void* sound;
    s64 serial;
};

static inline bool Playing(const base::snd::SoundHandle& handle) {
    const UnkSoundRefView_l559c58* ref = reinterpret_cast<const UnkSoundRefView_l559c58*>(handle.ref);
    return ref && ref->serial == handle.serial && handle.serial != -1 && ref->sound;
}

struct UnkEmmySoundSettings_l559c58 {
    u8 pad_0x0[0xd0];
    f32 volume;    // 0xd0
    f32 min_dist;  // 0xd4
    f32 max_dist;  // 0xd8
    u8 pad_0xdc[0x1b0 - 0xdc];
    bool tracked;  // 0x1b0
};

struct UnkEmmySettingsSource {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual void vf_0x38();
    virtual void vf_0x40();
    virtual void vf_0x48();
    virtual void vf_0x50();
    virtual void vf_0x58();
    virtual void vf_0x60();
    virtual void vf_0x68();
    virtual void vf_0x70();
    virtual void vf_0x78();
    virtual void vf_0x80();
    virtual void vf_0x88();
    virtual void vf_0x90();
    virtual void vf_0x98();
    virtual void vf_0xa0();
    virtual void vf_0xa8();
    virtual void vf_0xb0();
    virtual void vf_0xb8();
    virtual void vf_0xc0();
    virtual void vf_0xc8();
    virtual void vf_0xd0();
    virtual UnkEmmySoundSettings_l559c58* GetSettings();  // 0xd8
};

struct UnkEmmyMotion_l559c58 {
    u8 pad_0x0[0x118];
    f32 value;  // 0x118
};

struct UnkEmmyEntity_l559c58 {
    u8 pad_0x0[0x1f0];
    UnkEmmyMotion_l559c58* motion;  // 0x1f0
};

static inline bool NearZero(f32 value) {
    return value - 0.001f <= 0.0f && value + 0.001f >= 0.0f;
}

static inline void StopSound(UnkEmmyStateAI_b0193* self) {
    fn_7100d7c510(self->field_0x30, &self->sound, 0.0f, 0.0f);
    self->sound = g_unk_7108b6c460;
}

// CLEANUP(steering): padding: the unit's statics between the sound's path and its description
void fn_7100559c58(UnkEmmyStateAI_b0193* self) {
    if (!self->settings->GetSettings()->tracked) {
        if (Playing(self->sound))
            StopSound(self);
        return;
    }
    UnkEmmyMotion_l559c58* motion = reinterpret_cast<UnkEmmyEntity_l559c58*>(self->field_0x30)->motion;
    f32 value = motion ? motion->value : 0.0f;
    bool settled = NearZero(value);
    bool playing = Playing(self->sound);
    if (!settled) {
        if (playing)
            return;
        static UnkSoundDesc s_desc asm("g_unk_71726e2400");
        s_desc.path = s_sound_path;
        s_desc.kind.field_0x0 = 6;
        s_desc.field_0x6d = true;
        s_desc.field_0x38 = self->settings->GetSettings()->volume;
        s_desc.field_0x3c = self->settings->GetSettings()->min_dist;
        s_desc.field_0x40 = self->settings->GetSettings()->max_dist;
        s_desc.field_0x6c = true;
    } else if (playing) {
        StopSound(self);
    }
}
