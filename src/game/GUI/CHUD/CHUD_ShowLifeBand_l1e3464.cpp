// GUI::CHUD (unit 2751): shows the band the player's life is in (above 50, above 25, or below), when it changed:
// the energy icon, its glow, the panel and the frame blink, faster in the lowest band, or go back to plain white.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkGuiDisplayObject.h"
#include "game/UnkTU2747.h"
#include "types.h"

namespace unk_gui {
struct UnkColor;
void fn_71011cfc24(UnkGuiObj* object, const UnkColor& color, u32 value);
}  // namespace unk_gui

struct UnkPlayerLifeBand;
u32 CPlayerLifeComponent_GetCurrentLifeBand(UnkPlayerLifeBand* self);

char* fn_71011ce9b4(char* self);           // The object's blink, or null.
void fn_71011cecc4(UnkGuiDisplayObject* self, f32 value);  // Sets the blink's period.
void fn_71011ced1c(UnkGuiDisplayObject* self, f32 a, f32 b, f32 c, f32 d, f32 e, f32 f, bool flag);  // Blinks.

// Statics of this TU that aren't reconstructed: padding that puts the guard at its original distance
// from the period it guards.
namespace {
alignas(8) char unk_statics_0[0x7];
alignas(8) char unk_statics_1[0x7];
alignas(8) char unk_statics_2[0x7];
alignas(8) char unk_statics_3[0x7];
alignas(8) char unk_statics_4[0x7];
alignas(8) char unk_statics_5[0x7];
alignas(8) char unk_statics_6[0x7];
alignas(8) char unk_statics_7[0x7];
alignas(8) char unk_statics_8[0x7];
}  // namespace
// CLEANUP(steering): padding: the unit's unwritten 72 bytes of statics between the period and its guard
void refl_UnkStaticsUse_71011e3464(void** out) {
    out[0] = unk_statics_0;
    out[1] = unk_statics_1;
    out[2] = unk_statics_2;
    out[3] = unk_statics_3;
    out[4] = unk_statics_4;
    out[5] = unk_statics_5;
    out[6] = unk_statics_6;
    out[7] = unk_statics_7;
    out[8] = unk_statics_8;
}

struct UnkHudColor_l1e3464 {
    f32 r, g, b, a;

    UnkHudColor_l1e3464(f32 r_, f32 g_, f32 b_, f32 a_) : r(r_), g(g_), b(b_), a(a_) {}
};

static inline const unk_gui::UnkColor& AsColor(const UnkHudColor_l1e3464& color) {
    return reinterpret_cast<const unk_gui::UnkColor&>(color);
}

// What an object blinks with (fn_71011ce0d8).
struct UnkHudBlink_l1e3464 {
    u8 pad_0x0[0x24];
    f32 r, g, b, a;  // 0x24: the colour it blinks to
    f32 time;        // 0x34
};
static_assert(__builtin_offsetof(UnkHudBlink_l1e3464, time) == 0x34, "UnkHudBlink_l1e3464 layout");

// A reference to an object of the HUD's layout.
struct UnkHudRef_l1e3464 {
    u8 pad_0x0[0x10];
    UnkGuiDisplayObject* target;  // 0x10
};

struct UnkHud_l1e3464 {
    u8 pad_0x0[0x238];
    s32 life_band;  // 0x238
    u8 pad_0x23c[0x278 - 0x23c];
    UnkHudRef_l1e3464* energy_icon;  // 0x278
    u8 pad_0x280[0x2b0 - 0x280];
    UnkHudRef_l1e3464* energy_back_glow;  // 0x2b0
    UnkHudRef_l1e3464* hud_panel;         // 0x2b8
    UnkHudRef_l1e3464* frame_energy;      // 0x2c0
};
static_assert(__builtin_offsetof(UnkHud_l1e3464, energy_icon) == 0x278, "UnkHud_l1e3464 layout");
static_assert(__builtin_offsetof(UnkHud_l1e3464, frame_energy) == 0x2c0, "UnkHud_l1e3464 layout");

static inline UnkGuiDisplayObject* Target(UnkHudRef_l1e3464* ref) {
    return ref ? ref->target : nullptr;
}

static inline UnkHudBlink_l1e3464* BlinkOf(UnkGuiDisplayObject* object) {
    return reinterpret_cast<UnkHudBlink_l1e3464*>(fn_71011ce0d8(object));
}

// Ends the object's blink, if it has one; the callers then set its colour.
inline bool EndBlink_l1e3464(UnkHudRef_l1e3464* const& ref) {
    if (!fn_71011ce9b4(reinterpret_cast<char*>(Target(ref))))
        return false;
    fn_71011cecc4(Target(ref), -1.0f);
    return true;
}

// Ends the object's blink and fades it back to white.
inline void FadeToWhite_l1e3464(UnkHudRef_l1e3464* const& ref) {
    if (EndBlink_l1e3464(ref)) {
        fn_71011ce488(Target(ref), &AsColor(UnkHudColor_l1e3464(1.0f, 1.0f, 1.0f, 1.0f)));
        fn_71011ce208(Target(ref), 0.3f);
    }
}

// Ends the object's blink and turns it white at once.
inline void TurnWhite_l1e3464(UnkHudRef_l1e3464* const& ref) {
    if (EndBlink_l1e3464(ref)) {
        unk_gui::fn_71011cfc24(Target(ref), AsColor(UnkHudColor_l1e3464(1.0f, 1.0f, 1.0f, 1.0f)), 1);
    }
}

// Makes the object blink from the start, with this period.
inline void Blink_l1e3464(UnkHudRef_l1e3464* const& ref, const f32& period, f32 strength) {
    BlinkOf(Target(ref))->time = 0.0f;
    fn_71011ced1c(Target(ref), -1.0f, period, strength, 0.0f, 0.0f, 1.0f, true);
}

// The same, to a dark grey.
inline void BlinkDark_l1e3464(UnkHudRef_l1e3464* const& ref, const f32& period) {
    Blink_l1e3464(ref, period, 1.0f);
    UnkHudBlink_l1e3464* blink = BlinkOf(Target(ref));
    blink->r = 0.2f;
    blink->g = 0.2f;
    blink->b = 0.2f;
    blink->a = 1.0f;
}

struct UnkHud_5268;
struct UnkPlayerLife_5268;

// CLEANUP(steering): padding: the unit's unwritten 72 bytes of statics between the period and its guard
void fn_71011e3464(UnkHud_5268* hud, UnkPlayerLife_5268* life) {
    auto* self = reinterpret_cast<UnkHud_l1e3464*>(hud);
    s32 band = CPlayerLifeComponent_GetCurrentLifeBand(reinterpret_cast<UnkPlayerLifeBand*>(life));
    f32 period = 0.655f;
    static f32 s_fast_period = period * 0.5f;
    if (self->life_band == band)
        return;
    switch (CPlayerLifeComponent_GetCurrentLifeBand(reinterpret_cast<UnkPlayerLifeBand*>(life))) {
    case 0:
        FadeToWhite_l1e3464(self->hud_panel);
        FadeToWhite_l1e3464(self->frame_energy);
        TurnWhite_l1e3464(self->energy_back_glow);
        FadeToWhite_l1e3464(self->energy_icon);
        break;
    case 1:
        FadeToWhite_l1e3464(self->hud_panel);
        Blink_l1e3464(self->frame_energy, period, 2.5f);
        BlinkDark_l1e3464(self->energy_icon, period);
        Blink_l1e3464(self->energy_back_glow, period, 1.0f);
        break;
    case 2:
        TurnWhite_l1e3464(self->frame_energy);
        BlinkDark_l1e3464(self->energy_icon, s_fast_period);
        BlinkDark_l1e3464(self->hud_panel, s_fast_period);
        Blink_l1e3464(self->energy_back_glow, s_fast_period, 1.0f);
        break;
    }
    self->life_band = band;
}
