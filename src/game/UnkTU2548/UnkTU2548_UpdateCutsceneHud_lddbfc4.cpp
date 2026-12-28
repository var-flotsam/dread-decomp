// Unit 2548 (tools/tu_map.py, no reliable name): the visor HUD's per-frame update while a cutscene plays. The
// prologue shows a countdown and Adam's intro pages with their captions; the other cutscenes cue the
// videos by shot and set the screen's CRT effect.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <stdio.h>

#include "base/global/CName.h"
#include "base/global/CRntString.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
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
namespace unk_gui {
struct UnkGuiObj;
struct UnkColor;
void fn_71011cfc24(UnkGuiObj* object, const UnkColor& color, u32 value);
}  // namespace unk_gui
struct UnkCaptionId;
bool fn_7101192838(void* player, UnkCaptionId* caption, bool on_text, bool on_alt, bool loop, f32 volume);
f32 fn_7101192808(void* player);
struct UnkTunable2661_l068d04;
f32 fn_7101068d04(UnkTunable2661_l068d04* self);
struct UnkTunable2661_l06a818;
f32 fn_710106a818(UnkTunable2661_l06a818* self);
void fn_7100132af0(bool);

// The time's format by language, from language 1.
extern const char* const g_unk_7101aa98e0[] __attribute__((visibility("hidden")));
// The positions of the text label and of the time label.
__attribute__((visibility("hidden"))) extern const base::math::CVector2D g_unk_7101aa9948[2];

// The visor widget: its scene toggle at +0x18.
struct UnkVisorWidget_ddbfc4 {
    u8 pad_0x0[0x18];
    UnkToggle toggle;
};

// The visor HUD (src/game/UnkTU2548/UnkTU2548_Visor_ovb0261.cpp sets it up).
struct UnkVisorHud_ddbfc4 {
    UnkVisorWidget_ddbfc4* widget;    // 0x0
    UnkGuiDisplayObject* text_label;  // 0x8
    UnkGuiDisplayObject* time_label;  // 0x10
    bool active;                      // 0x18: a cutscene with a HUD effect plays
    f32 countdown;                    // 0x1c: seconds
    f32 page_delay;                   // 0x20
    f32 blink_time;                   // 0x24
    f32 progress;                     // 0x28: how far the caption's voice has got
    bool caption_shown;               // 0x2c
    bool blink;                       // 0x2d
};
static_assert(__builtin_offsetof(UnkVisorHud_ddbfc4, blink) == 0x2d, "layout");

// The members of a label read or set here.
struct UnkLabelView_ddbfc4 {
    u8 pad_0x0[0x13c];
    s32 depth;  // 0x13c
    u8 pad_0x140[0x44];
    bool field_0x184;
    u8 pad_0x185;
    bool depth_set;  // 0x186
    bool field_0x187;
    bool field_0x188;
    u8 pad_0x189[0x18f];
    f32 scroll;    // 0x318
    f32 progress;  // 0x31c

    void SetDepth(s32 value) {
        depth = value;
        depth_set = true;
    }
    void SetProgress(f32 value) {
        scroll = -1.0f;
        progress = value;
    }
};
static_assert(__builtin_offsetof(UnkLabelView_ddbfc4, progress) == 0x31c, "layout");
static inline UnkLabelView_ddbfc4* View(UnkGuiDisplayObject* label) {
    return reinterpret_cast<UnkLabelView_ddbfc4*>(label);
}

struct UnkLabelColor_ddbfc4 {
    f32 r, g, b, a;

    UnkLabelColor_ddbfc4(f32 red, f32 green, f32 blue, f32 alpha) : r(red), g(green), b(blue), a(alpha) {}
};
static inline void SetColor(UnkGuiDisplayObject* label, const UnkLabelColor_ddbfc4& color) {
    unk_gui::fn_71011cfc24(reinterpret_cast<unk_gui::UnkGuiObj*>(label),
                           reinterpret_cast<const unk_gui::UnkColor&>(color), 1);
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
    f32 time;  // 0x4bc
};
static_assert(__builtin_offsetof(UnkCutscene_ddbfc4, time) == 0x4bc, "layout");
struct UnkCutsceneManager_ddbfc4 {
    u8 pad_0x0[0x58];
    UnkCutscene_ddbfc4* current;  // 0x58
};
static inline UnkCutsceneManager_ddbfc4* Cutscenes() {
    return static_cast<UnkCutsceneManager_ddbfc4*>(g_unk_7101d47330);
}

// The video manager's alpha for the video shown (+0x118).
struct UnkVideoManager_ddbfc4 {
    u8 pad_0x0[0x118];
    f32 alpha;

    void Set(f32 value) { alpha = value; }
};
static inline UnkVideoManager* VideoManager() {
    UnkVideoManager* manager = g_unk_7101d47320;
    if (!manager) {
        manager = static_cast<UnkVideoManager*>(AllocateObject(0x150, 0x3f));
        fn_7100ef3494(manager);
        g_unk_7101d47320 = manager;
    }
    return manager;
}
static inline UnkVideoManager_ddbfc4* VideoAlpha() {
    return reinterpret_cast<UnkVideoManager_ddbfc4*>(VideoManager());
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

// Cues a video by shot: queued on `first`, started on the next shot, stopped on the one after.
static inline void Cue(u32 shot, u32 first, u32 channel) {
    switch (shot - first) {
    case 0:
        fn_7100f014e8(VideoManager(), channel);
        break;
    case 1:
        fn_7100f01838(VideoManager(), channel);
        break;
    case 2:
        fn_7100f011c4(VideoManager(), channel);
        break;
    }
}

// Clears one of the screen effect's parameters.
static inline void ClearEffect(const char* name) {
    CName param(name);
    const f32 none[4] = {0.0f, 0.0f, 0.0f, 0.0f};
    fn_7100219294(g_unk_7101d47300, param.hash, none, 0);
}

// Whether the root has to be told about the new label: it is set up already, or it is active and can be seen.
static inline bool NeedsRoot(UnkGuiDisplayObject* label) {
    UnkLabelView_ddbfc4* view = View(label);
    return !view->field_0x187 &&
           (view->field_0x188 || view->field_0x184 ||
            (fn_71011cde14(label)->field_0x3c && (fn_71011ceac0(label) || fn_71011ceb34(label))));
}

// The GUI root, its global's address loaded again.
// CLEANUP(steering): barrier: keeps this load of the global's address on its own
static inline UnkGuiRoot* RootAgain() {
    UnkGuiRoot** slot = &g_unk_717271e8f8;
    // Keeps this load of the global's address apart from the one the label was created with.
    asm("" : "+r"(slot));
    return *slot;
}

// Creates the label of the intro pages, hidden, on the root's menu.
static UnkGuiDisplayObject* NewLabel(UnkGuiRoot* root, const CStrId& name) {
    auto* label = static_cast<UnkGuiDisplayObject*>(AllocateObject(0x340, 0xc));
    fn_71011ebdb4(reinterpret_cast<UnkStruct_71011ebdb4*>(label));
    if (label) {
        label->vf_0x18();
        label->field_0x130 = name;
        if (NeedsRoot(label))
            fn_71011b5598(root, label);
    }
    return label;
}
// CLEANUP(steering): barrier: RootAgain's
static void CreateTextLabel(UnkVisorHud_ddbfc4* self) {
    self->text_label = NewLabel(g_unk_717271e8f8, CStrId("PrologueTextLabel", true));
    fn_71011d0088(self->text_label, true);
    fn_71011eec50(self->text_label, 0.365f);
    if (fn_710119c9f4(Language()) == 0xb)
        CLabel_SetFont(static_cast<UnkGuiLabel*>(self->text_label), CStrId("digital_occhefty", true));
    else
        CLabel_SetFont(static_cast<UnkGuiLabel*>(self->text_label), CStrId("digital_medium", true));
    fn_71011ed018(static_cast<UnkGuiLabel*>(self->text_label), 0);
    fn_71011ed084(self->text_label, 1);
    View(self->text_label)->SetDepth(-500000);
    fn_71011cde44(self->text_label, 2);
    fn_71011d968c(RootAgain()->root_object, self->text_label);
    fn_71011cdce8(self->text_label, false);
    fn_71011cdc30(self->text_label, false);
    self->text_label->vf_0xa0();
}

// The same for the label of the countdown.
// CLEANUP(steering): barrier: RootAgain's
static void CreateTimeLabel(UnkVisorHud_ddbfc4* self) {
    {
        UnkGuiRoot* root = g_unk_717271e8f8;
        CStrId name("PrologueTimeLabel", true);
        auto* label = static_cast<UnkGuiDisplayObject*>(AllocateObject(0x340, 0xc));
        fn_71011ebdb4(reinterpret_cast<UnkStruct_71011ebdb4*>(label));
        if (label) {
            label->vf_0x18();
            label->field_0x130 = name;
            if (NeedsRoot(label))
                fn_71011b5598(root, label);
        }
        self->time_label = label;
    }
    fn_71011d0088(self->time_label, true);
    fn_71011eec50(self->time_label, 0.4f);
    CLabel_SetFont(static_cast<UnkGuiLabel*>(self->time_label), CStrId("digital_small", true));
    fn_71011ed018(static_cast<UnkGuiLabel*>(self->time_label), 1);
    fn_71011ed084(self->time_label, 1);
    View(self->time_label)->SetDepth(-500000);
    fn_71011cde44(self->time_label, 2);
    fn_71011d968c(RootAgain()->root_object, self->time_label);
    fn_71011cdce8(self->time_label, false);
    fn_71011cdc30(self->time_label, false);
    self->time_label->vf_0xa0();
}

// The countdown as minutes, seconds and hundredths, in the language's format.
static inline CRntString FormatTime(const char* format, f32 time) {
    char buffer[128];
    s32 hundredths = (s32)((time - (f32)(s32)time) * 100.0f);
    s32 seconds = (s32)(time + (f32)hundredths * -0.01f) % 60;
    s32 minutes = (s32)(time - (f32)seconds) / 60;
    sprintf(buffer, format, minutes > 9 ? "" : "0", minutes, seconds > 9 ? "" : "0", seconds,
            hundredths > 9 ? "" : "0", hundredths);
    return CRntString(buffer);
}

// A text built empty, out of line.
struct UnkEmptyText_ddbfc4 {
    alignas(8) u8 storage[sizeof(CRntString)];

    CRntString& Text() { return *reinterpret_cast<CRntString*>(storage); }
    UnkEmptyText_ddbfc4() { fn_710007e6c4(storage); }
    ~UnkEmptyText_ddbfc4() { Text().~CRntString(); }
};

// Sets an intro page's text and the id of the caption spoken with it.
static inline void SetPage(CRntString& text, CStrId& caption, const char* page_text, const char* page_caption) {
    {
        CRntString page(page_text);
        CRntString_Assign(&text, &page);
    }
    caption.ReleaseAndTake(CStrId(page_caption, true));
}

static inline f32 Clamp(f32 v, f32 lo, f32 hi) {
    if (v <= lo)
        return lo;
    if (v >= hi)
        return hi;
    return v;
}

// The times at which the shot being played starts and ends.
static inline f32 ShotStart(UnkTake_cs* take) {
    return fn_7101068d04(reinterpret_cast<UnkTunable2661_l068d04*>(take));
}
static inline f32 ShotEnd(UnkTake_cs* take) {
    return fn_710106a818(reinterpret_cast<UnkTunable2661_l06a818*>(take));
}

// Fades the video in over the first half second of the shot being played and out over its last.
static inline void FadeVideoWithShot() {
    UnkTake_cs* take = Cutscenes()->current->take;
    f32 time = Cutscenes()->current->time;
    f32 start = ShotStart(take);
    f32 fade_out = ShotEnd(take) - 0.5f;
    f32 in = Clamp((time - start) * 2.0f, 0.0f, 1.0f);
    f32 out = 1.0f - Clamp((time - fade_out) * 2.0f, 0.0f, 1.0f);
    VideoAlpha()->Set(in * out);
}

// Takes the HUD down when the cutscene is over: the videos, the labels and the screen effects.
static void Stop(UnkVisorHud_ddbfc4* self) {
    VideoAlpha()->Set(1.0f);
    for (u32 channel = 0; channel < 79; ++channel) {
        if (channel != 25 && channel != 26)
            fn_7100f00f4c(VideoManager(), channel, true);
    }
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
    self->progress = 0.0f;
}

// CLEANUP(steering): barrier: RootAgain's keeps the root's address from being kept across the labels' set-up
void fn_7100ddbfc4(UnkVisorHud_ddbfc4* self, f32 dt) {
    if (!fn_7100219c4c(g_unk_7101d47300) || fn_7101198688(g_unk_7101d47330)) {
        if (self->active)
            Stop(self);
        return;
    }

    UnkCutscene_ddbfc4* cutscene = Cutscenes()->current;
    if (!cutscene)
        return;
    u32 shot = fn_7101068c80(reinterpret_cast<UnkCutsceneObject_cs*>(cutscene), cutscene->take);
    VideoAlpha()->Set(1.0f);

    bool tint = false;
    bool scanline = false;
    if (cutscene->def->id == 0x7cf38f126fc736ea) {
        // The prologue: the countdown and Adam's intro pages.
        fn_7100dddaa0(reinterpret_cast<Unk3_7100dddaa0*>(cutscene));
        self->active = true;
        bool page_shown = shot == 1 || shot == 4 || shot == 7 || shot == 11;
        bool time_shown = shot == 4 || shot == 7 || shot == 11;
        self->countdown -= dt;
        // The time's format: a point or a comma before the hundredths, by language.
        const s32 language = fn_710119c9f4(Language());
        const char* format = language >= 1 && language <= 13 ? g_unk_7101aa98e0[language - 1] : "%s%d:%s%d,%s%d";

        if (!self->text_label)
            CreateTextLabel(self);
        if (!self->time_label)
            CreateTimeLabel(self);

        {
            fn_71011cde64(self->text_label, &g_unk_7101aa9948[0], 1, 1);
            UnkLabelColor_ddbfc4 color(1.0f, 0.8f, 0.9f, 1.0f);
            SetColor(self->text_label, color);
        }
        {
            fn_71011cde64(self->time_label, &g_unk_7101aa9948[1], 1, 1);
            UnkLabelColor_ddbfc4 color(1.0f, 0.2f, 0.2f, 1.0f);
            SetColor(self->time_label, color);
            CRntString time = FormatTime(format, self->countdown);
            fn_71011cdce8(self->time_label, false);
            fn_71011cdc30(self->time_label, false);
            fn_71011ec424(self->time_label, time);
            fn_71011cdce8(self->time_label, true);
            fn_71011cdc30(self->time_label, time_shown);
            self->time_label->vf_0xa0();
            View(self->time_label)->SetProgress(1.0f);
        }

        UnkEmptyText_ddbfc4 text;
        CStrId caption;
        switch (shot) {
        case 1:
            self->page_delay -= dt;
            if (self->page_delay < 0.0f) {
                self->blink_time -= dt;
                {
                    CRntString time = FormatTime(format, self->countdown);
                    CRntString_Assign(&text.Text(), &time);
                }
                fn_71011cdce8(self->text_label, false);
                fn_71011cdc30(self->text_label, false);
                fn_71011ec424(self->text_label, text.Text());
                fn_71011cdce8(self->text_label, true);
                bool shown = true;
                if (self->blink_time > 0.0f) {
                    self->blink = !self->blink;
                    shown = self->blink;
                }
                fn_71011cdc30(self->text_label, shown);
                View(self->text_label)->SetProgress(1.0f);
                self->text_label->vf_0xa0();
            }
            break;
        case 4:
            if (self->countdown > 420.0f)
                self->countdown = 410.7f;
            SetPage(text.Text(), caption, "#DISPLAY_ADAM_INTRO_PAGE_1", "CAPTION_INTRO_PAGE_2");
            break;
        case 7:
            if (self->countdown > 240.0f)
                self->countdown = 230.3f;
            SetPage(text.Text(), caption, "#DISPLAY_ADAM_INTRO_PAGE_2", "CAPTION_INTRO_PAGE_3");
            break;
        case 11:
            if (self->countdown > 20.5f)
                self->countdown = 19.5f;
            SetPage(text.Text(), caption, "#DISPLAY_ADAM_INTRO_PAGE_3", "CAPTION_INTRO_PAGE_4");
            break;
        default:
            fn_71011cdce8(self->text_label, false);
            fn_71011cdc30(self->text_label, false);
            break;
        }

        if (page_shown) {
            if (!self->caption_shown) {
                self->progress = -1.0f;
                fn_7101192838(Captions(), reinterpret_cast<UnkCaptionId*>(&caption), false, true, true, 1.0f);
                self->caption_shown = true;
                fn_71011ec424(self->text_label, text.Text());
                fn_71011cdce8(self->text_label, true);
                fn_71011cdc30(self->text_label, true);
                fn_71011ef574(reinterpret_cast<UnkLabelTyper_b0035*>(self->text_label));
                self->text_label->vf_0xa0();
            }
            // The page scrolls with the voice; once the voice starts over, the page stays at its end.
            f32 progress = fn_7101192808(Captions());
            self->progress = self->progress <= progress ? progress : 1.0f;
            f32 scroll = Clamp(self->progress * 1.5f, 0.0f, 1.0f);
            View(self->text_label)->SetProgress(scroll);
            self->text_label->vf_0xa0();
        } else {
            self->caption_shown = false;
        }
    }

    if (cutscene->def->id == 0x1fa24ce3c94f59d4) {
        self->active = true;
        tint = shot == 2;
        Cue(shot, 1, 0x16);
    }

    if (cutscene->def->id == 0x4c3cd94b92f34574) {
        self->active = true;
        tint = shot == 1 || shot == 3 || shot == 5;
        scanline = shot == 9;
        switch (shot) {
        case 0:
            fn_7100f014e8(VideoManager(), 0x13);
            break;
        case 1:
            fn_7100f01838(VideoManager(), 0x13);
            break;
        case 2:
            fn_7100f011c4(VideoManager(), 0x13);
            fn_7100f014e8(VideoManager(), 0x14);
            break;
        case 3:
            fn_7100f01838(VideoManager(), 0x14);
            break;
        case 4:
            fn_7100f011c4(VideoManager(), 0x14);
            fn_7100f014e8(VideoManager(), 0x15);
            break;
        case 5:
            fn_7100f01838(VideoManager(), 0x15);
            break;
        case 6:
            fn_7100f011c4(VideoManager(), 0x15);
            fn_7100f014e8(VideoManager(), 0x12);
            break;
        case 9:
            fn_7100f01838(VideoManager(), 0x12);
            break;
        case 10:
            fn_7100f011c4(VideoManager(), 0x12);
            break;
        }
    }

    if (cutscene->def->id == 0x89ec0d3ed4a2a661) {
        self->active = true;
        scanline = shot == 2;
        Cue(shot, 1, 0x12);
    }

    if (cutscene->def->id == 0xdaa8b60a8edf6649) {
        self->active = true;
        tint = shot == 0x12;
        switch (shot) {
        case 7:
            fn_7100f014e8(VideoManager(), 0x1b);
            break;
        case 8: {
            fn_7100f01838(VideoManager(), 0x1b);
            UnkTake_cs* take = Cutscenes()->current->take;
            f32 time = Cutscenes()->current->time;
            f32 start = ShotStart(take);
            ShotEnd(take);
            f32 alpha = Clamp((time - start) * 2.0f, 0.0f, 1.0f);
            VideoAlpha()->Set(alpha);
            break;
        }
        case 9:
            fn_7100f011c4(VideoManager(), 0x1b);
            fn_7100f014e8(VideoManager(), 0x18);
            break;
        case 0x12:
            fn_7100f01838(VideoManager(), 0x18);
            break;
        case 0x13:
            fn_7100f011c4(VideoManager(), 0x18);
            break;
        }
    }

    if (cutscene->def->id == 0xf177e779b287bc85) {
        self->active = true;
        switch (shot) {
        case 2:
            fn_7100f014e8(VideoManager(), 0x1c);
            break;
        case 3:
            fn_7100f01838(VideoManager(), 0x1c);
            FadeVideoWithShot();
            break;
        case 4:
            fn_7100f011c4(VideoManager(), 0x1c);
            fn_7100f014e8(VideoManager(), 0x1d);
            break;
        case 5:
            fn_7100f01838(VideoManager(), 0x1d);
            FadeVideoWithShot();
            break;
        case 6:
            fn_7100f011c4(VideoManager(), 0x1d);
            fn_7100f014e8(VideoManager(), 0x1e);
            break;
        case 8:
            fn_7100f01838(VideoManager(), 0x1e);
            FadeVideoWithShot();
            break;
        case 9:
            fn_7100f011c4(VideoManager(), 0x1e);
            fn_7100f014e8(VideoManager(), 0x1f);
            break;
        case 0x15:
            fn_7100f01838(VideoManager(), 0x1f);
            FadeVideoWithShot();
            break;
        case 0x16:
            fn_7100f011c4(VideoManager(), 0x1f);
            break;
        }
    }

    if (cutscene->def->id == 0x9ca8fd9c750a13c9) {
        self->active = true;
        tint = shot == 8;
        Cue(shot, 7, 0x17);
    }

    if (cutscene->def->id == 0x00b3b3e51f7f61bb) {
        self->active = true;
        Cue(shot, 5, 0x21);
    }

    if (cutscene->def->id == 0x57c27e9899f495ad) {
        self->active = true;
        Cue(shot, 0x19, 0x20);
    }

    if (cutscene->def->id == 0xc46cf78085a27816) {
        fn_7100132af0(false);
        fn_7100132aa0(true);
        fn_7100132af0(true);
    }

    if (self->active) {
        fn_710020ad90(&self->widget->toggle, 100);
        fn_710020ac34(&self->widget->toggle, tint);
        {
            f32 effect[4] = {tint || scanline ? 1.0f : 0.0f, 0.0429f, 0.0f, 0.0f};
            if (scanline)
                effect[1] = 1.0f;
            fn_7100219294(g_unk_7101d47300, 0xd1a557a87747d6d7, effect, 0);
        }
        {
            f32 color[4] = {0.0f, 0.0f, 0.0f, 0.0f};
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
}
