// GUI::CHUD (unit 2751): the boss rush's panel. Writes the time that is left, makes its label and the panel behind
// it blink (faster below ten seconds) with an alarm sound at each step once less than a minute is left, and shows
// the panel while the game is being played.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <stdio.h>

#include "../../../game_aca57c/UnkBufferString.h"
#include "base/UnkTimedCurve.h"
#include "base/global/CRntString.h"
#include "base/global/timeline/CEvent.h"
#include "base/global/timeline/UnkWideStr_0x20.h"
#include "base/snd/SoundHandle.h"
#include "game/CBossAIComponent.h"
#include "game/UnkBufferStringPool.h"
#include "game/UnkGameManager.h"
#include "game/UnkGuiDisplayObject.h"
#include "game/UnkGuiLabel.h"
#include "game/UnkHms.h"
#include "game/UnkPlayer.h"
#include "game/UnkTU0.h"
#include "game/UnkTU2523.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2567.h"
#include "game/UnkTU2656.h"
#include "game/UnkTU2747.h"
#include "game/UnkTU58.h"
#include "types.h"

using UnkString20 = UnkBufferString<0x20, g_unk_7101a1b5a0>;

__attribute__((visibility("hidden"))) extern char g_unk_7101cb62b0[];  // "2a": how the two curves are shaped

struct UnkSurvivalConfig_c925c;
f32 fn_7100dc925c(UnkSurvivalConfig_c925c* self);  // the time left

// The colour a display object is drawn in, a component each.
void fn_71011cfa34(UnkGuiDisplayObject* self, f32 red);
void fn_71011cfab0(UnkGuiDisplayObject* self, f32 green);
void fn_71011cfb2c(UnkGuiDisplayObject* self, f32 blue);
// The label's glow.
void fn_71011ef71c(UnkGuiLabel* self, bool enabled);
void fn_71011ef728(UnkGuiLabel* self, f32 opacity);
void fn_71011ef730(UnkGuiLabel* self, f32 size);

// The two curves of the blinking and the alarm's sound (set up by CHUD_InitStatics).
struct UnkHudParams_l1e88e0;
struct UnkHudHandle_l1e88e0;
extern UnkHudParams_l1e88e0 g_unk_7172a0f7b0;
extern UnkHudParams_l1e88e0 g_unk_7172a0f888;
extern UnkHudHandle_l1e88e0 g_unk_7172a0f960;

struct UnkBouncingCurve_b51;
f32 fn_7100eb7530(UnkBouncingCurve_b51* self, f32 u);  // the curve's value at `u`

// The values a curve runs between and how long it takes.
struct UnkCurveRange_l1e2190 {
    f32 off_value;
    f32 on_value;
    f32 duration;

    void Assign(const UnkCurveRange_l1e2190& other) {
        off_value = other.off_value;
        on_value = other.on_value;
        duration = other.duration;
    }
};

// A curve's settings: its range and how it is shaped.
struct UnkCurveSettings_l1e2190 {
    UnkCurveRange_l1e2190 range;
    UnkString20 modifiers;
    u32 mode;

    UnkCurveSettings_l1e2190(const UnkCurveRange_l1e2190& r, const char* shape, u32 m)
        : range(r), modifiers(shape), mode(m) {}
};

// A curve that runs between an off and an on value (as fn_7100eb7358 drives it).
struct UnkBlinkCurve_l1e2190 {
    UnkTimedCurve curve;
    UnkCurveRange_l1e2190 range;  // 0x50
    UnkString20 modifiers;        // 0x60
    u32 mode;                     // 0xc8
    u8 pad_0xcc[4];
    f32 value;                    // 0xd0
    bool forward;                 // 0xd4
    bool on;                      // 0xd5

    // Takes `settings`; returns whether anything that shapes the curve changed.
    bool Set(const UnkCurveSettings_l1e2190& settings) {
        bool changed = settings.range.on_value != range.on_value ||
                       CRntString_KeysDiffer(settings.modifiers.Str(), modifiers.Str()) ||
                       settings.range.duration != range.duration;
        range.Assign(settings.range);
        CRntString_Assign(modifiers.Str(), settings.modifiers.Str());
        mode = settings.mode;
        return changed;
    }

    // Takes `settings` and switches the curve on, from the start when they changed.
    void Start(const UnkCurveSettings_l1e2190& settings) {
        if (Set(settings) && on)
            fn_7100eb7358(this, 0, 1);
        fn_7100eb7358(this, 1, 0);
    }
};
static_assert(__builtin_offsetof(UnkBlinkCurve_l1e2190, on) == 0xd5, "layout");

// The game's mode: its name and whether it is paused.
struct UnkGameMode_l1e2190 {
    void** vtable;
    base::global::CRntString name;  // 0x8

    bool vf_0x68() { return reinterpret_cast<bool (*)(UnkGameMode_l1e2190*)>(vtable[0x68 / 8])(this); }
};

struct UnkCutscenes_l1e2190 {
    u8 pad_0x0[0x58];
    void* current;  // 0x58: the cutscene that plays
};

// The player's component whose state 2 hides the panel.
struct UnkPlayerState_l1e2190 {
    u8 pad_0x0[0x70];
    s32 state;  // 0x70
};

struct UnkHud_l1e2190 {
    u8 pad_0x0[0x318];
    UnkGuiDisplayObject* boss_rush_panel;  // 0x318
    UnkGuiDisplayObject* time_bg;          // 0x320
    UnkGuiLabel* time_label;               // 0x328
    u8 pad_0x330[8];
    s32 last_alarm_step;                   // 0x338, -1 for none
    u8 pad_0x33c[0x4a8 - 0x33c];
    u8 time_alarm_sound[0x10];             // 0x4a8
};
static_assert(__builtin_offsetof(UnkHud_l1e2190, time_alarm_sound) == 0x4a8, "layout");

static inline UnkGameMode_l1e2190* GameMode() {
    return static_cast<UnkGameMode_l1e2190*>(g_unk_7101d47310->field_0x498);
}

// Whether the game is being played: in the "INGAME" mode, not paused and in no cutscene.
static inline bool IsPlaying() {
    return GameMode() && CRntString_EqualsCString(&GameMode()->name, "INGAME") && !GameMode()->vf_0x68() &&
           !static_cast<UnkCutscenes_l1e2190*>(g_unk_7101d47330)->current;
}

void fn_71011e2190(UnkHud_l1e2190* self) {
    UnkPlayer* player = fn_7100dec788(g_unk_7101d47310);
    bool shown = false;
    if (IsPlaying()) {
        bool fading = fn_7101053a0c(g_unk_7101d47310->field_0x1040);
        if (player && !fading && player->ammo)
            shown = reinterpret_cast<UnkPlayerState_l1e2190*>(player->ammo)->state != 2;
    }

    f32 time = fn_7100dc925c(reinterpret_cast<UnkSurvivalConfig_c925c*>(g_unk_71726bc570));
    u32 seconds = (u32)time;
    UnkHms hms;
    fn_7100081040(seconds, &hms);
    char digits[128];
    sprintf(digits, "%02u:%02u", hms.minutes, hms.seconds);
    // How often the time blinks a second.
    s32 rate = 0;
    if (seconds < 60)
        ++rate;
    if (seconds < 10)
        ++rate;
    {
        UnkGuiLabel* label = self->time_label;
        UnkWideStr_0x20 text;
        fn_7100066b38(&text, digits);
        fn_71011ec468(label, reinterpret_cast<const UnkGuiText&>(text), false);
        fn_7100066e44(&text);
    }
    fn_71011cd5a0(self->time_label);

    UnkCurveSettings_l1e2190 slow({0.0f, 1.0f, 0.5f}, g_unk_7101cb62b0, 2);
    UnkCurveSettings_l1e2190 fast({0.5f, 1.0f, 0.5f}, g_unk_7101cb62b0, 2);
    if (seconds < 60) {
        UnkBlinkCurve_l1e2190& slow_curve = reinterpret_cast<UnkBlinkCurve_l1e2190&>(g_unk_7172a0f7b0);
        UnkBlinkCurve_l1e2190& fast_curve = reinterpret_cast<UnkBlinkCurve_l1e2190&>(g_unk_7172a0f888);
        slow_curve.Start(slow);
        fast_curve.Start(fast);

        UnkBlinkCurve_l1e2190& curve = rate == 1 ? slow_curve : fast_curve;
        f32 phase = time + (rate == 1 ? 0.65f : 0.75f);
        f32 value = fn_7100eb7530(reinterpret_cast<UnkBouncingCurve_b51*>(&curve), (phase - (s32)phase) * rate);
        // The alarm's red, darker while the time blinks slowly.
        if (rate == 1) {
            fn_71011cfa34(self->time_bg, value * 0.2f);
            fn_71011cfab0(self->time_bg, value * 0.2f * 0.1f);
            fn_71011cfb2c(self->time_bg, value * 0.2f * 0.0f);
        } else {
            fn_71011cfa34(self->time_bg, value * 0.4f);
            fn_71011cfab0(self->time_bg, value * 0.4f * 0.1f);
            fn_71011cfb2c(self->time_bg, value * 0.4f * 0.0f);
        }
        // From white to red.
        f32 white = 1.0f - value;
        fn_71011cfa34(self->time_label, value + white);
        fn_71011cfab0(self->time_label, value * 0.1f + white);
        fn_71011cfb2c(self->time_label, value * 0.0f + white);
        fn_71011ef71c(self->time_label, true);
        fn_71011ef728(self->time_label, (rate == 1 ? 0.1f : 0.2f) * value);
        fn_71011ef730(self->time_label, 1.5f);

        s32 step = (s32)(time * rate);
        if (self->last_alarm_step == -1) {
            self->last_alarm_step = step;
        } else if (self->last_alarm_step != step) {
            self->last_alarm_step = step;
            reinterpret_cast<base::snd::SoundHandle&>(g_unk_7172a0f960) =
                fn_7100d7c45c(reinterpret_cast<UnkEntityWithSound*>(player), self->time_alarm_sound, nullptr, 0);
        }
    } else {
        self->last_alarm_step = -1;
        fn_71011cfa34(self->time_bg, 0.0f);
        fn_71011cfab0(self->time_bg, 0.0f);
        fn_71011cfb2c(self->time_bg, 0.0f);
        fn_71011cfa34(self->time_label, 1.0f);
        fn_71011cfab0(self->time_label, 1.0f);
        fn_71011cfb2c(self->time_label, 1.0f);
        fn_71011ef71c(self->time_label, false);
    }
    fn_71011cdce8(self->boss_rush_panel, shown);
}
