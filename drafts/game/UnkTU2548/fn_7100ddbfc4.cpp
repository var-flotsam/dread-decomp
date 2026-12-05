// Unit 2548 (tools/tu_map.py, no reliable name): the visor HUD's per-frame update while a cutscene plays.
// For the prologue cutscene it builds two labels ("PrologueTextLabel" and "PrologueTimeLabel") on the GUI
// root's menu, counts the countdown down and shows Adam's intro pages with their captions; for the other
// cutscenes it cues the music channels by shot and sets the screen's CRT effect. When no cutscene plays
// it stops the music channels, removes the labels and resets the HUD. Names and layouts are placeholders.
#include <math.h>
#include <stdio.h>

#include "base/global/CName.h"
#include "base/global/CRntString.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/global/StrIdInline.h"
#include "base/math/CVector.h"
#include "engine/scene/UnkToggle.h"
#include "game/GUI/CLabel.h"
#include "game/UnkCutsceneObject_cs.h"
#include "game/UnkGuiDisplayObject.h"
#include "game/UnkGuiLabel.h"
#include "game/UnkGuiRoot.h"
#include "game/UnkRenderManager.h"
#include "game/UnkTU0.h"
#include "game/UnkTU1643.h"
#include "game/UnkTU2578.h"
#include "game/UnkTU2661.h"
#include "game/UnkTU2728.h"
#include "game/UnkTU2730.h"
#include "game/UnkTU2733.h"
#include "game/UnkTU2744.h"
#include "game/UnkTU2747.h"
#include "game/UnkTU287.h"
#include "game/UnkTU315.h"
#include "game/UnkTU57.h"
#include "game/malloc.h"
#include "types.h"

using base::global::CName;
using base::global::CRntString;
using base::global::CStrId;

// Callees no header declares yet (types as their definitions or callers have them).
struct Unk3_7100dddaa0;
void fn_7100dddaa0(Unk3_7100dddaa0* self);
void fn_71011eec50(UnkGuiDisplayObject* label, f32 scale);
void fn_71011cfc24(UnkGuiDisplayObject* self, const f32* color, bool value);
void fn_71011ef574(UnkGuiDisplayObject* label);
struct UnkStruct_71011ebdb4;
struct UnkCaptionId;
bool fn_7101192838(void* player, UnkCaptionId* caption, bool a, bool b, bool c, f32 value);
f32 fn_7101192808(void* player);
struct UnkTunable2661_l068d04;
f32 fn_7101068d04(UnkTunable2661_l068d04* self);
struct UnkTunable2661_l06a818;
f32 fn_710106a818(UnkTunable2661_l06a818* self);
void fn_7100132af0(bool on);

// The positions of the labels.
extern const base::math::CVector2D g_unk_7101aa9948;
extern const base::math::CVector2D g_unk_7101aa9950;

// The visor widget: its scene toggle at +0x18.
struct UnkVisorWidget_ddbfc4 {
    u8 pad_0x0[0x18];
    UnkToggle toggle;
};

// The visor HUD (src/game/UnkTU2548/UnkTU2548_Visor_ovb0261.cpp sets it up).
struct UnkVisorHud_ddbfc4 {
    UnkVisorWidget_ddbfc4* widget;  // 0x0
    UnkGuiDisplayObject* text_label;  // 0x8
    UnkGuiDisplayObject* time_label;  // 0x10
    bool active;                      // 0x18: a cutscene with a HUD effect plays
    f32 countdown;                    // 0x1c: seconds
    f32 page_delay;                   // 0x20
    f32 blink_time;                   // 0x24
    f32 caption_alpha;                // 0x28
    bool caption_shown;               // 0x2c
    bool blink;                       // 0x2d
};
static_assert(__builtin_offsetof(UnkVisorHud_ddbfc4, blink) == 0x2d, "layout");

// The members of a label set here.
struct UnkLabelView_ddbfc4 {
    u8 pad_0x0[0x13c];
    u32 color;  // 0x13c
    u8 pad_0x140[0x44];
    bool field_0x184;
    u8 pad_0x185;
    bool field_0x186;
    bool field_0x187;
    bool field_0x188;
    u8 pad_0x189[0x18f];
    f32 field_0x318[2];
};
static_assert(__builtin_offsetof(UnkLabelView_ddbfc4, field_0x318) == 0x318, "layout");
static inline UnkLabelView_ddbfc4* View(UnkGuiDisplayObject* label) {
    return reinterpret_cast<UnkLabelView_ddbfc4*>(label);
}

// The cutscene being played, as read here.
struct UnkCutsceneDef_ddbfc4 {
    u8 pad_0x0[0x30];
    u64 id;  // 0x30: the cutscene's name hash
};
struct UnkCutscene_ddbfc4 {
    u8 pad_0x0[0x18];
    UnkCutsceneDef_ddbfc4* def;  // 0x18
    u8 pad_0x20[0x158];
    UnkTake_cs* take;  // 0x178
    u8 pad_0x180[0x33c];
    f32 frame;  // 0x4bc
};
static_assert(__builtin_offsetof(UnkCutscene_ddbfc4, frame) == 0x4bc, "layout");
struct UnkCutsceneManager_ddbfc4 {
    u8 pad_0x0[0x58];
    UnkCutscene_ddbfc4* current;  // 0x58
};
static inline UnkCutsceneManager_ddbfc4* Cutscenes() {
    return static_cast<UnkCutsceneManager_ddbfc4*>(g_unk_7101d47330);
}

// The music manager's volume (+0x118).
struct UnkMusicVolume_ddbfc4 {
    u8 pad_0x0[0x118];
    f32 volume;
};
static inline UnkStruct_0x128* Music() {
    UnkStruct_0x128* m = g_unk_7101d47320;
    if (!m) {
        m = static_cast<UnkStruct_0x128*>(AllocateObject(0x150, 0x3f));
        fn_7100ef3494(m);
        g_unk_7101d47320 = m;
    }
    return m;
}
static inline void SetMusicVolume(f32 volume) {
    reinterpret_cast<UnkMusicVolume_ddbfc4*>(Music())->volume = volume;
}

static inline UnkLanguage* Language() {
    UnkLanguage* language = g_unk_7101d47358;
    if (!language) {
        language = static_cast<UnkLanguage*>(AllocateObject(0x2068, 0x3f));
        fn_710119c020(language);
        g_unk_7101d47358 = language;
    }
    return language;
}

static inline void* Captions() {
    void* player = g_unk_7172758b20;
    if (!player) {
        player = AllocateObject(0x40, 0x3f);
        fn_7101192628(player);
        g_unk_7172758b20 = player;
    }
    return player;
}

// Cues a music channel by shot: queued on `First`, started on the next shot, stopped on the one after.
template <u32 First>
static inline void Cue(u32 shot, u32 channel) {
    switch (shot) {
    case First:
        fn_7100f014e8(Music(), channel);
        break;
    case First + 1:
        fn_7100f01838(Music(), channel);
        break;
    case First + 2:
        fn_7100f011c4(Music(), channel);
        break;
    }
}

// Clears one of the screen effect's parameters.
static inline void ClearEffect(const char* name) {
    CName param(name);
    const f32 none[4] = {0.0f, 0.0f, 0.0f, 0.0f};
    fn_7100219294(g_unk_7101d47300, param.hash, none, 0);
}

// A label named `name`, handed to the root when it is to be shown.
__attribute__((always_inline)) static inline UnkGuiDisplayObject* NewLabel(UnkGuiRoot* root, const char* name) {
    CStrId id(name, true);
    auto* label = static_cast<UnkGuiDisplayObject*>(AllocateObject(0x340, 0xc));
    fn_71011ebdb4(reinterpret_cast<UnkStruct_71011ebdb4*>(label));
    if (label) {
        label->vf_0x18();
        label->field_0x130 = id;
        UnkLabelView_ddbfc4* v = View(label);
        if (!v->field_0x187 &&
            (v->field_0x188 || v->field_0x184 ||
             (fn_71011cde14(label)->field_0x3c && (fn_71011ceac0(label) || fn_71011ceb34(label)))))
            fn_71011b5598(root, label);
    }
    return label;
}

// Sets a new label up in `font` (null: the language's) and adds it, hidden, to the root's menu. Inlined at
// both labels in the original; the attribute steers the inliner (its cost is over the threshold).
__attribute__((always_inline)) static inline void AddLabel(UnkGuiDisplayObject*& label, f32 scale, const char* font, u32 align) {
    fn_71011d0088(label, true);
    fn_71011eec50(label, scale);
    if (!font)
        font = fn_710119c9f4(Language()) == 0xb ? "digital_occhefty" : "digital_medium";
    {
        CStrId f(font, true);
        CLabel_SetFont(label, f);
    }
    fn_71011ed018(label, align);
    fn_71011ed084(label, 1);
    View(label)->color = 0xfff85ee0;
    View(label)->field_0x186 = true;
    fn_71011cde44(label, 2);
    fn_71011d968c(g_unk_717271e8f8->menu, label);
    fn_71011cdce8(label, false);
    fn_71011cdc30(label, false);
    label->vf_0xa0();
}

// The countdown as minutes, seconds and hundredths, in the language's format.
static inline void FormatTime(char* out, const char* format, f32 time) {
    s32 hundredths = (s32)((time - (f32)(s32)time) * 100.0f);
    s32 seconds = (s32)(time + (f32)hundredths * -0.01f) % 60;
    s32 whole = (s32)(time - (f32)seconds);
    sprintf(out, format, whole < 600 ? "0" : "", whole / 60, seconds < 10 ? "0" : "", seconds,
            hundredths < 10 ? "0" : "", hundredths);
}

static inline void SetText(UnkGuiDisplayObject* label, const CRntString& text) {
    fn_71011cdce8(label, false);
    fn_71011cdc30(label, false);
    fn_71011ec424(label, text);
}

// `v` clamped to [0, 1].
static inline f32 Saturate(f32 v) {
    f32 clamped = fminf(v, 1.0f);
    return v > 0.0f ? clamped : 0.0f;
}

// The music volume of a shot that fades in over its first half second and out over its last.
static inline f32 ShotFade() {
    UnkTake_cs* take = Cutscenes()->current->take;
    f32 frame = Cutscenes()->current->frame;
    f32 start = fn_7101068d04(reinterpret_cast<UnkTunable2661_l068d04*>(take));
    f32 end = fn_710106a818(reinterpret_cast<UnkTunable2661_l06a818*>(take));
    f32 in = (frame - start) * 2.0f;
    f32 out = (frame - (end - 0.5f)) * 2.0f;
    return Saturate(in) * (1.0f - Saturate(out));
}

void fn_7100ddbfc4(UnkVisorHud_ddbfc4* self, f32 dt) {
    if (!fn_7100219c4c(g_unk_7101d47300) || fn_7101198688(g_unk_7101d47330)) {
        if (!self->active)
            return;
        SetMusicVolume(1.0f);
        for (u32 channel = 0; channel < 79; ++channel)
            if (channel - 25 >= 2)
                fn_7100f00f4c(Music(), channel, true);
        fn_710020ac34(&self->widget->toggle, false);
        if (self->text_label) {
            fn_71011b57c4(g_unk_717271e8f8, self->text_label);
            self->text_label = nullptr;
        }
        if (self->time_label) {
            fn_71011b57c4(g_unk_717271e8f8, self->time_label);
            self->time_label = nullptr;
        }
        ClearEffect("CRT_SCANLINE");
        ClearEffect("COLOR_TINT");
        self->countdown = 600.0f;
        self->page_delay = 5.0f;
        self->active = false;
        self->caption_shown = false;
        self->blink = false;
        self->blink_time = 0.5f;
        self->caption_alpha = 0.0f;
        return;
    }

    UnkCutscene_ddbfc4* cutscene = Cutscenes()->current;
    if (!cutscene)
        return;
    u32 shot = fn_7101068c80(reinterpret_cast<UnkCutsceneObject_cs*>(cutscene), cutscene->take);
    SetMusicVolume(1.0f);

    bool tint = false;
    bool scanline = false;
    if (cutscene->def->id == 0x7cf38f126fc736ea) {
        // The prologue: the countdown and Adam's intro pages.
        fn_7100dddaa0(reinterpret_cast<Unk3_7100dddaa0*>(cutscene));
        u32 page = shot - 1;
        self->active = true;
        self->countdown -= dt;
        bool captioned = page == 0 || page == 3 || page == 6 || page == 10;
        bool time_shown = shot == 4 || shot == 7 || shot == 11;
        // The time's format: a point or a comma before the hundredths, by language.
        const char* format;
        switch (fn_710119c9f4(Language())) {
        case 1:
        case 5:
        case 7:
        case 8:
        case 10:
        case 11:
        case 12:
        case 13:
            format = "%s%d:%s%d.%s%d";
            break;
        default:
            format = "%s%d:%s%d,%s%d";
            break;
        }

        if (!self->text_label) {
            self->text_label = NewLabel(g_unk_717271e8f8, "PrologueTextLabel");
            AddLabel(self->text_label, 0.365f, nullptr, 0);
        }
        if (!self->time_label) {
            self->time_label = NewLabel(g_unk_717271e8f8, "PrologueTimeLabel");
            AddLabel(self->time_label, 0.4f, "digital_small", 1);
        }
        fn_71011cde64(self->text_label, &g_unk_7101aa9948, 1, 1);
        const f32 text_color[4] = {1.0f, 0.8f, 0.9f, 1.0f};
        fn_71011cfc24(self->text_label, text_color, true);
        fn_71011cde64(self->time_label, &g_unk_7101aa9950, 1, 1);
        const f32 time_color[4] = {1.0f, 0.2f, 0.2f, 1.0f};
        fn_71011cfc24(self->time_label, time_color, true);

        char buffer[88];
        FormatTime(buffer, format, self->countdown);
        CRntString text(buffer);
        SetText(self->time_label, text);
        fn_71011cdce8(self->time_label, true);
        fn_71011cdc30(self->time_label, time_shown);
        self->time_label->vf_0xa0();
        View(self->time_label)->field_0x318[0] = -1.0f;
        View(self->time_label)->field_0x318[1] = 1.0f;
        // The time's text is released and the string made empty again (out of line) for the page's text.
        text.~CRntString();
        fn_710007e6c4(&text);

        CStrId caption(base::global::StrIdInline(), "", true);
        switch (page) {
        case 0:
            self->page_delay -= dt;
            if (self->page_delay < 0.0f) {
                FormatTime(buffer, format, self->countdown);
                self->blink_time -= dt;
                {
                    CRntString time(buffer);
                    CRntString_Assign(&text, &time);
                }
                SetText(self->text_label, text);
                bool shown = true;
                fn_71011cdce8(self->text_label, true);
                if (self->blink_time > 0.0f) {
                    shown = !self->blink;
                    self->blink = !self->blink;
                }
                fn_71011cdc30(self->text_label, shown);
                View(self->text_label)->field_0x318[0] = -1.0f;
                View(self->text_label)->field_0x318[1] = 1.0f;
                self->text_label->vf_0xa0();
            }
            break;
        case 3:
            if (self->countdown > 420.0f)
                self->countdown = 410.7f;
            {
                CRntString page_text("#DISPLAY_ADAM_INTRO_PAGE_1");
                CRntString_Assign(&text, &page_text);
            }
            caption = CStrId("CAPTION_INTRO_PAGE_2", true);
            break;
        case 6:
            if (self->countdown > 240.0f)
                self->countdown = 230.3f;
            {
                CRntString page_text("#DISPLAY_ADAM_INTRO_PAGE_2");
                CRntString_Assign(&text, &page_text);
            }
            caption = CStrId("CAPTION_INTRO_PAGE_3", true);
            break;
        case 10:
            if (self->countdown > 20.5f)
                self->countdown = 19.5f;
            {
                CRntString page_text("#DISPLAY_ADAM_INTRO_PAGE_3");
                CRntString_Assign(&text, &page_text);
            }
            caption = CStrId("CAPTION_INTRO_PAGE_4", true);
            break;
        default:
            fn_71011cdce8(self->text_label, false);
            fn_71011cdc30(self->text_label, false);
            break;
        }

        if (captioned) {
            if (!self->caption_shown) {
                self->caption_alpha = -1.0f;
                fn_7101192838(Captions(), reinterpret_cast<UnkCaptionId*>(&caption), false, true, true, 1.0f);
                self->caption_shown = true;
                fn_71011ec424(self->text_label, text);
                fn_71011cdce8(self->text_label, true);
                fn_71011cdc30(self->text_label, true);
                fn_71011ef574(self->text_label);
                self->text_label->vf_0xa0();
            }
            f32 alpha = fn_7101192808(Captions());
            if (alpha < self->caption_alpha)
                alpha = 1.0f;
            self->caption_alpha = alpha;
            f32 scaled = alpha * 1.5f;
            if (scaled <= 0.0f)
                scaled = 0.0f;
            View(self->text_label)->field_0x318[0] = -1.0f;
            View(self->text_label)->field_0x318[1] = scaled;
            self->text_label->vf_0xa0();
        } else {
            self->caption_shown = false;
        }
    }

    if (cutscene->def->id == 0x1fa24ce3c94f59d4) {
        tint = shot == 2;
        self->active = true;
        Cue<1>(shot, 0x16);
    }

    if (cutscene->def->id == 0x4c3cd94b92f34574) {
        self->active = true;
        scanline = shot == 9;
        tint = shot == 5 || (shot | 2) == 3;
        switch (shot) {
        case 0:
            fn_7100f014e8(Music(), 0x13);
            break;
        case 1:
            fn_7100f01838(Music(), 0x13);
            break;
        case 2:
            fn_7100f011c4(Music(), 0x13);
            fn_7100f014e8(Music(), 0x14);
            break;
        case 3:
            fn_7100f01838(Music(), 0x14);
            break;
        case 4:
            fn_7100f011c4(Music(), 0x14);
            fn_7100f014e8(Music(), 0x15);
            break;
        case 5:
            fn_7100f01838(Music(), 0x15);
            break;
        case 6:
            fn_7100f011c4(Music(), 0x15);
            fn_7100f014e8(Music(), 0x12);
            break;
        case 9:
            fn_7100f01838(Music(), 0x12);
            break;
        case 10:
            fn_7100f011c4(Music(), 0x12);
            break;
        }
    }

    if (cutscene->def->id == 0x89ec0d3ed4a2a661) {
        scanline = shot == 2;
        self->active = true;
        Cue<1>(shot, 0x12);
    }

    if (cutscene->def->id == 0xdaa8b60a8edf6649) {
        self->active = true;
        tint = shot == 0x12;
        switch (shot) {
        case 7:
            fn_7100f014e8(Music(), 0x1b);
            break;
        case 8: {
            fn_7100f01838(Music(), 0x1b);
            UnkTake_cs* take = Cutscenes()->current->take;
            f32 frame = Cutscenes()->current->frame;
            f32 start = fn_7101068d04(reinterpret_cast<UnkTunable2661_l068d04*>(take));
            fn_710106a818(reinterpret_cast<UnkTunable2661_l06a818*>(take));
            SetMusicVolume(Saturate((frame - start) * 2.0f));
            break;
        }
        case 9:
            fn_7100f011c4(Music(), 0x1b);
            fn_7100f014e8(Music(), 0x18);
            break;
        case 0x12:
            fn_7100f01838(Music(), 0x18);
            break;
        case 0x13:
            fn_7100f011c4(Music(), 0x18);
            break;
        }
    }

    if (cutscene->def->id == 0xf177e779b287bc85) {
        self->active = true;
        switch (shot) {
        case 2:
            fn_7100f014e8(Music(), 0x1c);
            break;
        case 3:
            fn_7100f01838(Music(), 0x1c);
            SetMusicVolume(ShotFade());
            break;
        case 4:
            fn_7100f011c4(Music(), 0x1c);
            fn_7100f014e8(Music(), 0x1d);
            break;
        case 5:
            fn_7100f01838(Music(), 0x1d);
            SetMusicVolume(ShotFade());
            break;
        case 6:
            fn_7100f011c4(Music(), 0x1d);
            fn_7100f014e8(Music(), 0x1e);
            break;
        case 8:
            fn_7100f01838(Music(), 0x1e);
            SetMusicVolume(ShotFade());
            break;
        case 9:
            fn_7100f011c4(Music(), 0x1e);
            fn_7100f014e8(Music(), 0x1f);
            break;
        case 0x15:
            fn_7100f01838(Music(), 0x1f);
            SetMusicVolume(ShotFade());
            break;
        case 0x16:
            fn_7100f011c4(Music(), 0x1f);
            break;
        }
    }

    if (cutscene->def->id == 0x9ca8fd9c750a13c9) {
        tint = shot == 8;
        self->active = true;
        Cue<7>(shot, 0x17);
    }

    if (cutscene->def->id == 0x00b3b3e51f7f61bb) {
        self->active = true;
        Cue<5>(shot, 0x21);
    }

    if (cutscene->def->id == 0x57c27e9899f495ad) {
        self->active = true;
        Cue<0x19>(shot, 0x20);
    }

    if (cutscene->def->id == 0xc46cf78085a27816) {
        fn_7100132af0(false);
        fn_7100132aa0(true);
        fn_7100132af0(true);
    }

    if (self->active) {
        fn_710020ad90(&self->widget->toggle, 100);
        fn_710020ac34(&self->widget->toggle, tint);
        f32 color[4] = {tint || scanline ? 1.0f : 0.0f, scanline ? 1.0f : 0.0429f, 0.0f, 0.0f};
        fn_7100219294(g_unk_7101d47300, 0xd1a557a87747d6d7, color, 0);
        color[0] = 0.0f;
        color[1] = 0.0f;
        color[2] = 0.0f;
        color[3] = 0.0f;
        if (tint) {
            color[0] = 0.2f;
            color[1] = 1.0f;
            color[2] = 0.2f;
            color[3] = 0.3f;
        } else if (scanline) {
            color[0] = 1.0f;
            color[1] = 0.0f;
            color[2] = 0.0f;
            color[3] = 1.0f;
        }
        fn_7100219294(g_unk_7101d47300, 0x4b93841b1f20eed7, color, 0);
    }
}
