// Unit 260 (render passes): the final combine pass. It binds the frame, the dirt mask and the bloom textures, then
// hands the pass its colour settings, the noise flicker, the vignette and the scan lines. Names and layouts are
// placeholders.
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

extern u8 g_unk_716e59602c __attribute__((visibility("hidden")));   // whether the scan lines are on
extern u8 g_unk_716e596030 __attribute__((visibility("hidden")));   // asks for another flicker at once
extern f32 g_unk_716e596040 __attribute__((visibility("hidden")));  // the noise
extern f32 g_unk_716e59604c __attribute__((visibility("hidden")));  // the wave's phase

// The names of the two size parameters, which stand among the unit's other settings at +0x18 and +0x20.
static inline void* DisplaySizeName() { return &g_unk_716e596050[6]; }
static inline void* ScaledSizeName() { return &g_unk_716e596050[8]; }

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

struct UnkRenderOwner_b0237 {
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
static_assert(__builtin_offsetof(UnkRenderOwner_b0237, noise) == 0x1bc, "layout");
static_assert(__builtin_offsetof(UnkRenderOwner_b0237, sub_0x4110) == 0x4110, "layout");
static_assert(__builtin_offsetof(UnkRenderOwner_b0237, list_0xadb8) == 0xadb8, "layout");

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

// The noise's strength with up to 3% added at random.
static inline f32 Flicker(f32 strength) { return Clamp01(strength * (Random01() * 0.3f * 0.1f + 1.0f)); }

u64 fn_71001dc608(UnkRenderOwner_b0237* self) {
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
    reinterpret_cast<UnkTargetData_l1dc608*>(self->target)->noise_scale = amount * 0.9f + rest;
    f32 dt = reinterpret_cast<UnkFrameTimer_l1dc608*>(g_unk_7101d47328)->frame_time;

    // The noise jumps to another strength whenever its timer runs out or the settings ask for it.
    static f32 s_flicker = Flicker(strength);
    f32 flicker = s_flicker;
    g_unk_7101a1e988 -= dt * 0.33f;
    if (g_unk_7101a1e988 < 0.0f) {
        g_unk_7101a1e988 = 0.01666f;
        s_flicker = Flicker(strength);
    }
    if (g_unk_716e596030) {
        g_unk_7101a1e988 = 0.01666f;
        flicker = Flicker(strength);
        g_unk_716e596030 = 0;
        s_flicker = flicker;
    }

    g_unk_716e59604c += dt * (g_unk_7101a1e974 * 2.857f);
    f32 darkness = flicker + fabsf(amount * 0.052f * sinf(g_unk_716e59604c));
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
    if (g_unk_716e59602c) {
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
    CVector4D tint;
    tint.x = Blend(self->overlay[0], self->tint[0], self->overlay_weight);
    tint.y = Blend(self->overlay[1], self->tint[1], self->overlay_weight);
    tint.z = Blend(self->overlay[2], self->tint[2], self->overlay_weight);
    tint.w = Blend(1.0f, self->tint[3], self->overlay_weight);
    CVector4D noisy_tint;
    noisy_tint.x = Blend(1.0f, tint.x, 0.256f);
    noisy_tint.y = Blend(1.0f, tint.y, 0.256f);
    noisy_tint.z = Blend(0.0f, tint.z, 0.256f);
    noisy_tint.w = Blend(1.0f, tint.w, 0.256f);
    UnkVector4D mixed = noisy_tint * amount + tint * rest;
    fn_710007b518(&noisy_tint, &mixed);
    fn_710014cff0(sub, &s_color_tint, &noisy_tint, 1);

    u64 result = fn_710014d1a0(sub);
    fn_71001cdd70(self->target);
    return result;
}
