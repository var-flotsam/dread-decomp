// UnkTU811 (CEmmyAIComponent's unit): keeps the EMMI's three looping sounds (+0x294e8) in step with its
// state. When it is stopped (fn_71005436e8) or its owner's state is 2 they fade out; otherwise the first
// plays whenever it is not playing, and the other two play or fade out as the flag at +0x14c5a says.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CFilePathStrId.h"
#include "base/global/CStrId.h"
#include "base/snd/UnkSound.h"
#include "game/UnkEmmyStateAI_b0193.h"
#include "game/UnkTU811.h"
#include "game/sound/UnkSoundDesc.h"
#include "base/snd/SoundHandle.h"
#include "types.h"
#include "game/UnkTU2523.h"

using base::global::CStrId;
using base::global::CFilePathStrId;

struct UnkEntityWithSound;

// The unit's sound paths (set by the unit's static initialiser, not written yet).
static CFilePathStrId g_unk_71726e2010;
static CFilePathStrId g_unk_71726e2018;
static CFilePathStrId g_unk_71726e2020;
static CFilePathStrId g_unk_71726e2028;
static CFilePathStrId g_unk_71726e2030;

// The handle's view of the reference block.
struct UnkSoundRefView_l5596c4 {
    UnkSound* sound;
    s64 serial;
};

static inline UnkSound* Playing(const base::snd::SoundHandle& handle) {
    const UnkSoundRefView_l5596c4* ref = reinterpret_cast<const UnkSoundRefView_l5596c4*>(handle.ref);
    if (ref && ref->serial == handle.serial && handle.serial != -1)
        return ref->sound;
    return nullptr;
}

static inline bool IsPlaying(const base::snd::SoundHandle& handle) { return Playing(handle) != nullptr; }

// Fades the sound out if it is playing; says whether it was.
static inline bool FadeOut(const base::snd::SoundHandle& handle) {
    if (UnkSound* sound = Playing(handle)) {
        fn_7100105a80(sound, 0.2f, 0.0f);
        return true;
    }
    return false;
}

// The tunables the sounds' distances come from.
struct UnkEmmySoundParams_l5596c4 {
    u8 pad_0x0[0xb4];
    f32 min_distance;  // 0xb4
    f32 max_distance;  // 0xb8
    f32 volume;        // 0xbc
    f32 volume_2;      // 0xc0
};

struct UnkEmmySoundConfig_l5596c4;
struct UnkEmmySoundConfigVtable_l5596c4 {
    u8 pad_0x0[0xd8];
    const UnkEmmySoundParams_l5596c4* (*Params)(UnkEmmySoundConfig_l5596c4* self);  // 0xd8
};
struct UnkEmmySoundConfig_l5596c4 {
    UnkEmmySoundConfigVtable_l5596c4* vtable;

    const UnkEmmySoundParams_l5596c4* Params() { return vtable->Params(this); }
};

struct UnkEmmyState_l5596c4 {
    u8 pad_0x0[0x70];
    s32 state;  // 0x70
};

struct UnkEmmyEntity_l5596c4 {
    u8 pad_0x0[0x1b8];
    UnkEmmyState_l5596c4* state;  // 0x1b8
};

// The AI's flags from +0x14c58 on.
struct UnkEmmySoundFlags_l5596c4 {
    bool field_0x0;
    bool field_0x1;
    bool loud;  // 0x2
};

// The AI's three looping sounds (+0x294e8) and, further on, what their volumes come from.
struct UnkEmmyLoops_l5596c4 {
    base::snd::SoundHandle sounds[3];
    u8 pad_0x30[0x9f8 - 0x30];
    UnkEmmySoundConfig_l5596c4* config;  // 0x9f8
};

static inline UnkEmmyEntity_l5596c4* Entity(UnkEmmyStateAI_b0193* self) {
    return reinterpret_cast<UnkEmmyEntity_l5596c4*>(self->field_0x30);
}

static inline base::snd::SoundHandle Play(UnkEmmyStateAI_b0193* self, UnkSoundDesc* desc) {
    return fn_7100d7c374(reinterpret_cast<UnkEntityWithSound*>(self->field_0x30), desc,
                         const_cast<CStrId*>(&g_empty_str_id), false, true, true);
}

// Statics of this TU that aren't reconstructed: padding that puts the sound description and its guard at
// their original offsets from the paths in the TU's merged globals.
namespace {
alignas(8) char unk_statics_0[8];
alignas(8) char unk_statics_1[8];
alignas(8) char unk_statics_2[8];
alignas(8) char unk_statics_3[8];
alignas(8) char unk_statics_4[8];
alignas(8) char unk_statics_5[8];
alignas(8) char unk_statics_6[8];
alignas(8) char unk_statics_7[8];
alignas(8) char unk_statics_8[8];
alignas(8) char unk_statics_9[8];
alignas(8) char unk_statics_10[8];
alignas(8) char unk_statics_11[8];
alignas(8) char unk_statics_12[8];
alignas(8) char unk_statics_13[8];
alignas(8) char unk_statics_14[8];
alignas(8) char unk_statics_15[8];
alignas(8) char unk_statics_16[8];
alignas(8) char unk_statics_17[8];
alignas(8) char unk_statics_18[8];
alignas(8) char unk_statics_19[8];
alignas(8) char unk_statics_20[8];
alignas(8) char unk_statics_21[8];
alignas(8) char unk_statics_22[8];
alignas(8) char unk_statics_23[8];
alignas(8) char unk_statics_24[8];
alignas(8) char unk_statics_25[8];
alignas(8) char unk_statics_26[8];
alignas(8) char unk_statics_27[8];
alignas(8) char unk_statics_28[8];
alignas(8) char unk_statics_29[8];
alignas(8) char unk_statics_30[8];
alignas(8) char unk_statics_31[8];
alignas(8) char unk_statics_32[8];
alignas(8) char unk_statics_33[8];
alignas(8) char unk_statics_34[8];
alignas(8) char unk_statics_35[8];
alignas(8) char unk_statics_36[8];
alignas(8) char unk_statics_37[8];
alignas(8) char unk_statics_38[8];
alignas(8) char unk_statics_39[8];
alignas(8) char unk_statics_40[8];
alignas(8) char unk_statics_41[8];
alignas(8) char unk_statics_42[8];
alignas(8) char unk_statics_43[8];
alignas(8) char unk_statics_44[8];
alignas(8) char unk_statics_45[8];
alignas(8) char unk_statics_46[8];
alignas(8) char unk_statics_47[8];
alignas(8) char unk_statics_48[8];
alignas(8) char unk_statics_49[8];
alignas(8) char unk_statics_50[8];
alignas(8) char unk_statics_51[8];
alignas(8) char unk_statics_52[8];
alignas(8) char unk_statics_53[8];
alignas(8) char unk_statics_54[8];
alignas(8) char unk_statics_55[8];
alignas(8) char unk_statics_56[8];
alignas(8) char unk_statics_57[8];
alignas(8) char unk_statics_58[8];
alignas(8) char unk_statics_59[8];
alignas(8) char unk_statics_60[8];
alignas(8) char unk_statics_61[8];
alignas(8) char unk_statics_62[8];
alignas(8) char unk_statics_63[8];
alignas(8) char unk_statics_64[8];
alignas(8) char unk_statics_65[8];
alignas(8) char unk_statics_66[8];
alignas(8) char unk_statics_67[8];
alignas(8) char unk_statics_68[8];
alignas(8) char unk_statics_69[8];
alignas(8) char unk_statics_70[8];
alignas(8) char unk_statics_71[8];
alignas(8) char unk_statics_72[8];
alignas(8) char unk_statics_73[8];
alignas(8) char unk_statics_74[8];
alignas(8) char unk_statics_75[8];
alignas(8) char unk_statics_76[8];
alignas(8) char unk_statics_77[8];
alignas(8) char unk_statics_78[8];
alignas(8) char unk_statics_79[8];
alignas(8) char unk_statics_80[8];
alignas(8) char unk_statics_81[8];
alignas(8) char unk_statics_82[8];
alignas(8) char unk_statics_83[8];
alignas(8) char unk_statics_84[8];
alignas(8) char unk_statics_85[8];
alignas(8) char unk_statics_86[0x30];
alignas(8) char unk_statics_87[0x70];
char unk_statics_anchor;
}  // namespace
// CLEANUP(steering): padding: stands in for the unit's unwritten statics between the sound statics
void refl_UnkStaticsUse_71005596c4(void** out) {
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
    out[88] = &unk_statics_anchor;
    out[89] = &g_unk_71726e2018;
    out[90] = &g_unk_71726e2020;
}

// CLEANUP(steering): padding: stands in for the unit's unwritten statics between the sound statics
void fn_71005596c4(UnkEmmyStateAI_b0193* self) {
    UnkEmmyLoops_l5596c4& loops = reinterpret_cast<UnkEmmyLoops_l5596c4&>(self->field_0x294e8);
    UnkEmmySoundFlags_l5596c4& flags = reinterpret_cast<UnkEmmySoundFlags_l5596c4&>(self->field_0x14c58);
    flags.field_0x0 = false;
    UnkEmmyEntity_l5596c4* entity;
    if (fn_71005436e8(reinterpret_cast<UnkEmmyAIComponent_b46a1*>(self)) ||
        ((entity = Entity(self)) && entity->state && entity->state->state == 2)) {
        FadeOut(loops.sounds[0]);
        if (!FadeOut(loops.sounds[1]))
            FadeOut(loops.sounds[2]);
        return;
    }
    static UnkSoundDesc s_sound asm("g_unk_71726e2390");
    s_sound.kind.field_0x0 = 6;
    s_sound.field_0x6d = true;
    s_sound.field_0x3c = loops.config->Params()->min_distance;
    s_sound.field_0x40 = loops.config->Params()->max_distance;
    s_sound.field_0x44 = 1.0f;
    s_sound.field_0x6c = false;
    if (!IsPlaying(loops.sounds[0])) {
        s_sound.path = g_unk_71726e2010;
        s_sound.field_0x38 = loops.config->Params()->volume;
        loops.sounds[0] = Play(self, &s_sound);
        flags.field_0x1 = false;
    }
    {
        bool loud = flags.loud;
        UnkSound* playing = Playing(loops.sounds[1]);
        if (loud) {
            if (!playing) {
                s_sound.path = g_unk_71726e2028;
                s_sound.field_0x38 = loops.config->Params()->volume_2;
                loops.sounds[1] = Play(self, &s_sound);
            }
        } else if (playing) {
            fn_7100105a80(Playing(loops.sounds[1]), 0.2f, 0.0f);
        }
    }
    {
        bool loud = flags.loud;
        bool playing = IsPlaying(loops.sounds[2]);
        if (loud) {
            if (!playing) {
                s_sound.path = g_unk_71726e2030;
                s_sound.field_0x38 = loops.config->Params()->volume_2;
                loops.sounds[2] = Play(self, &s_sound);
            }
        } else if (playing) {
            fn_7100105a80(Playing(loops.sounds[2]), 0.2f, 0.0f);
        }
    }
}
