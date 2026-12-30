// build-flags: debug-info
// Unit 260 (render passes): the final combine pass. It binds the frame, the dirt mask and the bloom textures, then
// hands the pass its colour settings, the noise flicker, the vignette and the scan lines.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>
#include <stdlib.h>
#include <string.h>

#include "base/global/CStrId.h"
#include "base/math/CVector4D.h"
#include "base/math/CVectorOps.h"
#include "base/tunable/CTunable.h"
#include "game/ResizeStrIdEntryArray.h"
#include "game/UnkTU0.h"
#include "game/UnkTU151.h"
#include "game/UnkTU179.h"
#include "game/UnkTU259.h"
#include "game/UnkTU260.h"
#include "types.h"

using base::global::CStrId;
using base::math::CVector4D;
using base::math::UnkVector4D;

struct UnkGraphicsSystem;

extern CStrId g_unk_716e5961e0 __attribute__((visibility("hidden")));
extern u64 g_unk_716e596000;  // the texture bound in slot 2
extern u64 g_unk_716e596018;  // the texture bound in slot 6
extern f32 g_unk_7101a1e974 __attribute__((visibility("hidden")));   // the wave's speed
extern u8 g_unk_7101a1e96c __attribute__((visibility("hidden")));    // whether the noise is on
extern f32 g_unk_7101a1e988 __attribute__((visibility("hidden")));   // the time left to the next flicker
extern const CVector4D g_unk_7101647c4c __attribute__((visibility("hidden")));

// The settings of the unit this pass reads. Its other statics are stood in for, so that these lie together as the
// original has them.
struct UnkSwitch_l1dc608 {
    bool on;
    u8 pad_0x1[3];
};
alignas(4) static char unk_statics_0[4];
static UnkSwitch_l1dc608 g_unk_716e59602c;  // whether the scan lines are on
static UnkSwitch_l1dc608 g_unk_716e596030;  // asks for another flicker at once
alignas(4) static char unk_statics_1[4];
alignas(4) static char unk_statics_2[4];
alignas(4) static char unk_statics_3[4];
static f32 g_unk_716e596040;  // the noise
alignas(4) static char unk_statics_4[4];
static f32 g_unk_716e59604c;  // the wave's phase
alignas(8) static char g_unk_716e596068[8];  // the names of the two size parameters
alignas(8) static char g_unk_716e596070[8];
alignas(8) static char unk_statics_5[8];
alignas(8) static char unk_statics_6[8];
alignas(8) static char unk_statics_7[8];
alignas(8) static char unk_statics_8[8];
alignas(8) static char unk_statics_9[8];
alignas(8) static char unk_statics_10[8];
alignas(8) static char unk_statics_11[8];
alignas(8) static char unk_statics_12[8];
alignas(8) static char unk_statics_13[8];
alignas(8) static char unk_statics_14[8];
alignas(8) static char unk_statics_15[8];
alignas(8) static char unk_statics_16[8];
alignas(8) static char unk_statics_17[8];
alignas(8) static char unk_statics_18[8];
alignas(8) static char unk_statics_19[8];
alignas(8) static char unk_statics_20[8];
alignas(8) static char unk_statics_21[8];
alignas(8) static char unk_statics_22[8];
alignas(8) static char unk_statics_23[8];
alignas(8) static char unk_statics_24[8];
alignas(8) static char unk_statics_25[8];
alignas(8) static char unk_statics_26[8];
alignas(8) static char unk_statics_27[8];
alignas(8) static char unk_statics_28[8];
alignas(8) static char unk_statics_29[8];
alignas(8) static char unk_statics_30[8];
alignas(8) static char unk_statics_31[8];
alignas(8) static char unk_statics_32[8];
alignas(8) static char unk_statics_33[8];
alignas(8) static char unk_statics_34[8];
alignas(8) static char unk_statics_35[8];
alignas(8) static char unk_statics_36[8];
alignas(8) static char unk_statics_37[8];
alignas(8) static char unk_statics_38[8];
alignas(8) static char unk_statics_39[8];
alignas(8) static char unk_statics_40[8];
alignas(8) static char unk_statics_41[8];
alignas(8) static char unk_statics_42[8];
alignas(8) static char unk_statics_43[8];
alignas(8) static char unk_statics_44[8];
alignas(8) static char unk_statics_45[8];
alignas(8) static char unk_statics_46[8];
alignas(8) static char unk_statics_47[8];
alignas(8) static char unk_statics_48[8];
alignas(8) static char unk_statics_49[8];
alignas(8) static char unk_statics_50[8];
alignas(8) static char unk_statics_51[8];
alignas(8) static char unk_statics_52[8];
alignas(8) static char unk_statics_53[8];
alignas(8) static char unk_statics_54[8];
alignas(8) static char unk_statics_55[8];
alignas(8) static char unk_statics_56[8];
alignas(8) static char unk_statics_57[8];
alignas(8) static char unk_statics_58[8];
alignas(8) static char unk_statics_59[8];
alignas(8) static char unk_statics_60[8];
alignas(8) static char unk_statics_61[8];
alignas(8) static char unk_statics_62[8];
alignas(8) static char unk_statics_63[8];
alignas(8) static char unk_statics_64[8];
alignas(8) static char unk_statics_65[8];
alignas(8) static char unk_statics_66[8];
alignas(8) static char unk_statics_67[8];
alignas(8) static char unk_statics_68[8];
alignas(8) static char unk_statics_69[8];
alignas(8) static char unk_statics_70[8];
alignas(8) static char unk_statics_71[8];
alignas(8) static char unk_statics_72[8];
alignas(8) static char unk_statics_73[8];
alignas(8) static char unk_statics_74[8];
alignas(8) static char unk_statics_75[8];
alignas(8) static char unk_statics_76[8];
alignas(8) static char unk_statics_77[8];
alignas(8) static char unk_statics_78[8];
alignas(8) static char unk_statics_79[8];
alignas(8) static char unk_statics_80[8];
alignas(8) static char unk_statics_81[8];
alignas(8) static char unk_statics_82[8];
alignas(8) static char unk_statics_83[8];
alignas(8) static char unk_statics_84[8];
alignas(8) static char unk_statics_85[8];
alignas(8) static char unk_statics_86[8];
alignas(8) static char unk_statics_87[8];
alignas(8) static char unk_statics_88[8];
alignas(8) static char unk_statics_89[8];
alignas(8) static char unk_statics_90[8];
alignas(8) static char unk_statics_91[8];
alignas(8) static char unk_statics_92[8];
alignas(8) static char unk_statics_93[8];
alignas(8) static char unk_statics_94[8];
alignas(8) static char unk_statics_95[8];
alignas(8) static char unk_statics_96[8];
alignas(8) static char unk_statics_97[8];
alignas(8) static char unk_statics_98[8];
alignas(8) static char unk_statics_99[8];
alignas(8) static char unk_statics_100[8];
alignas(8) static char unk_statics_101[8];
alignas(8) static char unk_statics_102[8];
alignas(8) static char unk_statics_103[8];
alignas(8) static char unk_statics_104[8];
alignas(8) static char unk_statics_105[8];
alignas(8) static char unk_statics_106[8];
alignas(8) static char unk_statics_107[8];
alignas(8) static char unk_statics_108[8];
alignas(8) static char unk_statics_109[8];
alignas(8) static char unk_statics_110[8];
alignas(8) static char unk_statics_111[8];
alignas(8) static char unk_statics_112[8];
alignas(8) static char unk_statics_113[8];
alignas(8) static char unk_statics_114[8];
alignas(8) static char unk_statics_115[8];
alignas(8) static char unk_statics_116[8];
alignas(8) static char unk_statics_117[8];
alignas(8) static char unk_statics_118[8];
alignas(8) static char unk_statics_119[8];
// CLEANUP(steering): padding: the unit's other statics, which the compiler merges into one block with these by size
void refl_UnkStaticsUse_71001dc608(void** out) {
    out[0] = unk_statics_0;
    out[1] = &g_unk_716e59602c;
    out[2] = &g_unk_716e596030;
    out[3] = unk_statics_1;
    out[4] = unk_statics_2;
    out[5] = unk_statics_3;
    out[6] = &g_unk_716e596040;
    out[7] = unk_statics_4;
    out[8] = unk_statics_5;
    out[9] = unk_statics_6;
    out[10] = unk_statics_7;
    out[11] = g_unk_716e596068;
    out[12] = g_unk_716e596070;
    out[13] = unk_statics_8;
    out[14] = unk_statics_9;
    out[15] = unk_statics_10;
    out[16] = unk_statics_11;
    out[17] = unk_statics_12;
    out[18] = unk_statics_13;
    out[19] = unk_statics_14;
    out[20] = unk_statics_15;
    out[21] = unk_statics_16;
    out[22] = unk_statics_17;
    out[23] = unk_statics_18;
    out[24] = unk_statics_19;
    out[25] = unk_statics_20;
    out[26] = unk_statics_21;
    out[27] = unk_statics_22;
    out[28] = unk_statics_23;
    out[29] = unk_statics_24;
    out[30] = unk_statics_25;
    out[31] = unk_statics_26;
    out[32] = unk_statics_27;
    out[33] = unk_statics_28;
    out[34] = unk_statics_29;
    out[35] = unk_statics_30;
    out[36] = unk_statics_31;
    out[37] = unk_statics_32;
    out[38] = unk_statics_33;
    out[39] = unk_statics_34;
    out[40] = unk_statics_35;
    out[41] = unk_statics_36;
    out[42] = unk_statics_37;
    out[43] = unk_statics_38;
    out[44] = unk_statics_39;
    out[45] = unk_statics_40;
    out[46] = unk_statics_41;
    out[47] = unk_statics_42;
    out[48] = unk_statics_43;
    out[49] = unk_statics_44;
    out[50] = unk_statics_45;
    out[51] = unk_statics_46;
    out[52] = unk_statics_47;
    out[53] = unk_statics_48;
    out[54] = unk_statics_49;
    out[55] = unk_statics_50;
    out[56] = unk_statics_51;
    out[57] = unk_statics_52;
    out[58] = unk_statics_53;
    out[59] = unk_statics_54;
    out[60] = unk_statics_55;
    out[61] = unk_statics_56;
    out[62] = unk_statics_57;
    out[63] = unk_statics_58;
    out[64] = unk_statics_59;
    out[65] = unk_statics_60;
    out[66] = unk_statics_61;
    out[67] = unk_statics_62;
    out[68] = unk_statics_63;
    out[69] = unk_statics_64;
    out[70] = unk_statics_65;
    out[71] = unk_statics_66;
    out[72] = unk_statics_67;
    out[73] = unk_statics_68;
    out[74] = unk_statics_69;
    out[75] = unk_statics_70;
    out[76] = unk_statics_71;
    out[77] = unk_statics_72;
    out[78] = unk_statics_73;
    out[79] = unk_statics_74;
    out[80] = unk_statics_75;
    out[81] = unk_statics_76;
    out[82] = unk_statics_77;
    out[83] = unk_statics_78;
    out[84] = unk_statics_79;
    out[85] = unk_statics_80;
    out[86] = unk_statics_81;
    out[87] = unk_statics_82;
    out[88] = unk_statics_83;
    out[89] = unk_statics_84;
    out[90] = unk_statics_85;
    out[91] = unk_statics_86;
    out[92] = unk_statics_87;
    out[93] = unk_statics_88;
    out[94] = unk_statics_89;
    out[95] = unk_statics_90;
    out[96] = unk_statics_91;
    out[97] = unk_statics_92;
    out[98] = unk_statics_93;
    out[99] = unk_statics_94;
    out[100] = unk_statics_95;
    out[101] = unk_statics_96;
    out[102] = unk_statics_97;
    out[103] = unk_statics_98;
    out[104] = unk_statics_99;
    out[105] = unk_statics_100;
    out[106] = unk_statics_101;
    out[107] = unk_statics_102;
    out[108] = unk_statics_103;
    out[109] = unk_statics_104;
    out[110] = unk_statics_105;
    out[111] = unk_statics_106;
    out[112] = unk_statics_107;
    out[113] = unk_statics_108;
    out[114] = unk_statics_109;
    out[115] = unk_statics_110;
    out[116] = unk_statics_111;
    out[117] = unk_statics_112;
    out[118] = unk_statics_113;
    out[119] = unk_statics_114;
    out[120] = unk_statics_115;
    out[121] = unk_statics_116;
    out[122] = unk_statics_117;
    out[123] = unk_statics_118;
    out[124] = unk_statics_119;
}

static inline void* DisplaySizeName() { return g_unk_716e596068; }
static inline void* ScaledSizeName() { return g_unk_716e596070; }

void fn_710015c3f0(UnkBoundTarget* target);
void* fn_71001d086c(UnkGraphicsSystem* self, const CStrId* key);
void fn_71001d0a64(UnkRenderTargetA1* target, f32 value);

struct UnkFrameTimer_l1dc608 {
    u8 pad_0x0[0x30];
    f32 frame_time;  // 0x30
};

struct UnkTargetData_l1dc608 {
    u8 pad_0x0[0x5c];
    f32 gamma;  // 0x5c
    u8 pad_0x60[0x317ac1c - 0x60];
    f32 noise_scale;  // 0x317ac1c

    void SetNoiseScale(f32 scale) { noise_scale = scale; }
};

// A bind list that keeps its entries in raw storage and grows with empty ones.
struct UnkGrowingList_l1da83c {
    u32 count;
    u8 storage[16 * sizeof(UnkBoundTarget*)];
    void* tail;

    UnkBoundTarget** Entries() { return reinterpret_cast<UnkBoundTarget**>(storage); }

    void Resize(u32 size) {
        if (count < size) {
            memset(Entries() + count, 0, (size - count) * sizeof(UnkBoundTarget*));
            count = size;
        }
    }

    UnkBoundTarget*& At(u32 index) {
        Resize(index + 1);
        return Entries()[index];
    }
};

struct UnkRenderOwner_l1dc608 {
    u8 pad_0x0[0xf0];
    UnkRenderTargetA1* target;  // 0xf0
    u8 pad_0xf8[0x8];
    u8 viewport_0x100[0x18];  // 0x100
    u64 field_0x118;          // 0x118
    u32 field_0x120;          // 0x120
    u32 field_0x124;          // 0x124
    u8 pad_0x128[0x190 - 0x128];
    f32 exposure;       // 0x190
    f32 gamma;          // 0x194
    f32 saturation;     // 0x198
    f32 contrast;       // 0x19c
    f32 brightness;     // 0x1a0
    f32 tint[4];        // 0x1a4
    f32 vibrance;       // 0x1b4
    f32 dirt_strength;  // 0x1b8
    CVector4D noise;    // 0x1bc
    u8 pad_0x1cc[0x470 - 0x1cc];
    UnkBoundTarget* slots_0x470[3];  // 0x470
    u32 slot_index;                  // 0x488
    u8 pad_0x48c[0x4a0 - 0x48c];
    f32 overlay[3];      // 0x4a0
    f32 overlay_weight;  // 0x4ac
    u8 pad_0x4b0[0x4110 - 0x4b0];
    UnkSetupSub_b0237 sub_0x4110;  // 0x4110
    u8 pad_0x4111[0xadb8 - 0x4111];
    UnkGrowingList_l1da83c list_0xadb8;  // 0xadb8

    // Takes the current ring slot, steps the index on and returns what the slot binds.
    void* NextBound() {
        UnkBoundTarget* cur = slots_0x470[slot_index];
        fn_710015c3f0(cur);
        u32 next = slot_index + 1;
        slot_index = next == 3 ? 0 : next;
        return fn_710015c450(cur);
    }
};
static_assert(__builtin_offsetof(UnkRenderOwner_l1dc608, noise) == 0x1bc, "layout");
static_assert(__builtin_offsetof(UnkRenderOwner_l1dc608, sub_0x4110) == 0x4110, "layout");
static_assert(__builtin_offsetof(UnkRenderOwner_l1dc608, list_0xadb8) == 0xadb8, "layout");

// A size and its reciprocal, as the passes take them.
struct UnkSizeParams_l1dc0a0 {
    f32 width;
    f32 height;
    f32 inv_width;
    f32 inv_height;
    UnkSizeParams_l1dc0a0(f32 w, f32 h) : width(w), height(h), inv_width(1.0f / w), inv_height(1.0f / h) {}
};

static inline void SetTexture(UnkSetupSub_b0237* sub, u32 slot, void* texture) {
    fn_710014cb98(sub, slot, &texture, 1, 1);
}

static inline f32 Random01() { return (f32)((rand() & 0x7fff) * (1.0 / 32767.0)); }

static inline f32 Clamp01(f32 v) { return v <= 0.0f ? 0.0f : (v >= 1.0f ? 1.0f : v); }

static inline f32 Blend(f32 over, f32 under, f32 weight) { return over * weight + under * (1.0f - weight); }

// Moves a phase on by a step and returns it.
static inline f32 Advance(f32& phase, f32 step) {
    phase += step;
    return phase;
}

// The noise's strength with up to 3% added at random.
static inline f32 Flicker(f32 strength) { return Clamp01(strength * (Random01() * 0.3f * 0.1f + 1.0f)); }

// CLEANUP(steering): padding: the unit's other statics, which the compiler merges into one block with these by size
u64 fn_71001dc608(UnkRenderOwner_l1dc608* self) {
    fn_71001cdd6c(self->target, g_unk_716e5961e0);
    UnkSetupSub_b0237* sub = &self->sub_0x4110;
    fn_710014d150(sub, self->viewport_0x100, 1);
    u64 a = self->field_0x118;
    u32 b = self->field_0x120;
    u32 c = *reinterpret_cast<u32*>(reinterpret_cast<u8*>(&self->field_0x118) + 0xc);
    UnkSetupArg_b0237 arg;
    arg.a = a;
    arg.b = b;
    arg.c = c;
    fn_710014d17c(sub, &arg);

    void* bound = self->NextBound();
    fn_710014c864(sub, self->slots_0x470[self->slot_index], 0);
    fn_710014cb98(sub, 0, &bound, 1, 1);
    SetTexture(sub, 1, fn_710015c450(self->list_0xadb8.At(1)));
    fn_710014cb98(sub, 2, &g_unk_716e596000, 1, 1);
    SetTexture(sub, 5, fn_71001d086c(reinterpret_cast<UnkGraphicsSystem*>(self->target), &(const CStrId&)CStrId("DIRT_MASK", true)));
    fn_710014cb98(sub, 6, &g_unk_716e596018, 1, 1);

    f32 global_gamma = reinterpret_cast<UnkTargetData_l1dc608*>(self->target)->gamma;
    static CStrId s_exposure("g_fExposure", true);
    static CStrId s_gamma("g_fGamma", true);
    static CStrId s_saturation("g_fSaturation", true);
    static CStrId s_contrast("g_fContrast", true);
    static CStrId s_brightness("g_fBrightness", true);
    static CStrId s_color_tint("g_vColorTint", true);
    static CStrId s_color_vibrance("g_fColorVibrance", true);
    static CStrId s_dirt_mask_mult("g_fDirtMaskMult", true);
    static CStrId s_noise_mult("g_vNoiseMult", true);
    static CStrId s_global_gamma("g_fGlobalGamma", true);
    static CStrId s_darkness_level("g_fDarknessLevel", true);
    static CStrId s_vignette("g_vVignetteCfg", true);
    static CStrId s_crt_scan_line("g_vCrtScanLineCfg", true);

    f32 amount = g_unk_716e596040;
    f32 strength = amount * 0.172f;
    if (!g_unk_7101a1e96c) {
        amount = 0.0f;
        strength = 0.0f;
    }
    f32 rest = 1.0f - amount;
    reinterpret_cast<UnkTargetData_l1dc608*>(self->target)->SetNoiseScale(amount * 0.9f + rest);
    f32 dt = reinterpret_cast<UnkFrameTimer_l1dc608*>(g_unk_7101d47328)->frame_time;

    // The noise jumps to another strength whenever its timer runs out or the settings ask for it.
    static f32 s_flicker = Flicker(strength);
    f32 flicker = s_flicker;
    g_unk_7101a1e988 -= dt * 0.33f;
    if (g_unk_7101a1e988 < 0.0f) {
        g_unk_7101a1e988 = 0.01666f;
        s_flicker = Flicker(strength);
    }
    if (g_unk_716e596030.on) {
        g_unk_7101a1e988 = 0.01666f;
        flicker = Flicker(strength);
        g_unk_716e596030.on = false;
        s_flicker = flicker;
    }

    const f32 speed = g_unk_7101a1e974 * 2.857f;
    f32 phase = Advance(g_unk_716e59604c, dt * speed);
    const f32 amplitude = amount * 0.052f;
    const f32 wave = amplitude * sinf(phase);
    f32 darkness = flicker + fabsf(wave);
    f32 darkness_level[4] = {darkness, darkness * 1.381f, 0.0f, 0.0f};
    fn_710014cff0(sub, &s_darkness_level, darkness_level, 1);

    f32 vignette_strength = Clamp01(darkness * 3.2f);
    f32 vignette[4] = {0.047f, 0.975f, fn_71001d0ac0(self->target), vignette_strength};
    fn_710014cff0(sub, &s_vignette, vignette, 1);

    global_gamma = amount * 0.75f + global_gamma;
    fn_71001d0a64(self->target, amount > 0.0f ? 1.0f : 0.0f);
    UnkVector4D noise = self->noise * amount;

    f32 display_w = static_cast<f32>(fn_7100132f80());
    f32 display_h = static_cast<f32>(fn_7100132f90());
    f32 scaled_w = fn_71001d08f4(self->target) * display_w;
    f32 scaled_h = fn_71001d08f4(self->target) * display_h;
    UnkSizeParams_l1dc0a0 scaled(scaled_w, scaled_h);
    fn_710014cff0(sub, ScaledSizeName(), &scaled, 1);
    UnkSizeParams_l1dc0a0 display(display_w, display_h);
    fn_710014cff0(sub, DisplaySizeName(), &display, 1);

    CVector4D scan_lines = g_unk_7101647c4c;
    if (g_unk_716e59602c.on) {
        scan_lines.x = fn_71001d0ac0(self->target) * 0.72f;
        scan_lines.y = 0.042900003f;
        scan_lines.z = 1.0f;
        scan_lines.w = 1.0f;
    }
    fn_710014cff0(sub, &s_crt_scan_line, &scan_lines, 1);

    fn_710014cff0(sub, &s_exposure, &self->exposure, 1);
    fn_710014cff0(sub, &s_gamma, &self->gamma, 1);
    fn_710014cff0(sub, &s_saturation, &self->saturation, 1);
    fn_710014cff0(sub, &s_contrast, &self->contrast, 1);
    fn_710014cff0(sub, &s_brightness, &self->brightness, 1);
    fn_710014cff0(sub, &s_color_vibrance, &self->vibrance, 1);
    fn_710014cff0(sub, &s_dirt_mask_mult, &self->dirt_strength, 1);
    fn_710014cff0(sub, &s_noise_mult, &noise, 1);
    fn_710014cff0(sub, &s_global_gamma, &global_gamma, 1);

    // The tint with the overlay's colour mixed in, then faded towards its brighter form by the noise.
    CVector4D tint = {self->overlay[0] * self->overlay_weight + self->tint[0] * (1.0f - self->overlay_weight),
                      self->overlay[1] * self->overlay_weight + self->tint[1] * (1.0f - self->overlay_weight),
                      self->overlay[2] * self->overlay_weight + self->tint[2] * (1.0f - self->overlay_weight),
                      self->overlay_weight + self->tint[3] * (1.0f - self->overlay_weight)};
    CVector4D noisy_tint = {Blend(1.0f, tint.x, 0.256f), Blend(1.0f, tint.y, 0.256f), Blend(0.0f, tint.z, 0.256f),
                            Blend(1.0f, tint.w, 0.256f)};
    UnkVector4D mixed = noisy_tint * amount + tint * rest;
    fn_710007b518(&noisy_tint, &mixed);
    fn_710014cff0(sub, &s_color_tint, &noisy_tint, 1);

    u64 result = RunPass_b0237(sub);
    fn_71001cdd70(self->target);
    return result;
}
