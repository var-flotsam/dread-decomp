// Unit 2557 (loading screen): sets the loading screen up when it is not showing yet. In the boss rush it builds
// the labels of the bosses' count, the times and their difference, the next boss's title and name, its picture and
// Samus's stats; then it gives the pages their number labels and shows the first page.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <stdio.h>
#include <wchar.h>

#include "../../../src/game_s7/UnkGuiS7.h"
#include "base/UnkAtExit.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CStrId.h"
#include "base/global/timeline/CEvent.h"
#include "base/math/CVectorOps.h"
#include "base/tunable/CTunable.h"
#include "engine/scene/UnkToggle.h"
#include "game/CBossAIComponent.h"
#include "game/GUI/CLabel.h"
#include "game/UnkGuiDisplayObject.h"
#include "game/UnkGuiLabel.h"
#include "game/UnkGuiRoot.h"
#include "game/UnkHms.h"
#include "game/UnkMinimapVec3.h"
#include "game/UnkMinimapView.h"
#include "game/UnkMutexLock.h"
#include "game/UnkRenderManager.h"
#include "game/UnkTU0.h"
#include "game/UnkTU223.h"
#include "game/UnkTU254.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2733.h"
#include "game/UnkTU2744.h"
#include "game/UnkTU2747.h"
#include "game/UnkTU287.h"
#include "game/UnkTU441.h"
#include "game/UnkTU58.h"
#include "game/UnkTunableLabelView_b0266.h"
#include "types.h"

using base::global::CFilePathStrId;
using base::global::CStrId;
using base::math::CVector2D;

struct UnkStruct_71011ebdb4;

// As src/game/UnkAdamDialog.cpp declares it.
struct UnkDialogText {
    u8 unk_0x0[0x20];
    ~UnkDialogText() { fn_7100066e44(this); }
};

struct UnkLayoutText;

// Joins UTF-32 text and a text, and two texts.
UnkDialogText fn_71000670d0(const char32_t* left, const UnkDialogText& right);
UnkDialogText fn_71000670a0(const UnkDialogText& left, const UnkGuiText& right);

// A boss's name (its localization key), and the path of the next boss's picture.
const u64* fn_7100ddb6b0(u32 kind, bool alternate);
CFilePathStrId fn_7100ddb670();

#define HIDDEN __attribute__((visibility("hidden"))) extern
// The texts: localization keys, an opening brace, and the format of a page's number.
HIDDEN const char32_t g_unk_7101648324[];
HIDDEN const char32_t g_unk_7101648678[];
HIDDEN const char32_t g_unk_7101648724[];
HIDDEN const char32_t g_unk_7101648744[];
HIDDEN const char32_t g_unk_7101648898[];
HIDDEN const wchar_t g_unk_7101648908[];
// The labels' positions; the difference's are the languages' that give its title a label of its own.
HIDDEN CVector2D g_unk_7101aa9b80;
HIDDEN CVector2D g_unk_7101aa9b88;
HIDDEN CVector2D g_unk_7101aa9b90;
HIDDEN CVector2D g_unk_7101aa9b98;
HIDDEN CVector2D g_unk_7101aa9ba0;
HIDDEN CVector2D g_unk_7101aa9bd0;
HIDDEN CVector2D g_unk_7101aa9bd8;
HIDDEN CVector2D g_unk_7101aa9be0;
HIDDEN CVector2D g_unk_7101aa9be8;
HIDDEN CVector2D g_unk_7101aa9bf0;
HIDDEN CVector2D g_unk_7101aa9bf8;
HIDDEN CVector2D g_unk_7101aa9c00[4];  // the boss's title and name, without and with the picture above
HIDDEN CVector2D g_unk_7101aa9c20;
HIDDEN CVector2D g_unk_7101aa9c28;
HIDDEN CVector2D g_unk_7101aa9c30;

// The boss's picture: its node, a dirty flag and its view.
struct UnkBossPicture_le10d80 {
    u8 pad_0x0[0x18];
    u8 node[0xfb];  // 0x18
    bool dirty;     // 0x113
    u8 pad_0x114[0x178 - 0x114];
    UnkMinimapView* view;  // 0x178

    void SetViewPos(const CVector2D& pos) {
        UnkMinimapView* v = view;
        v->pos = pos;
        fn_71001c36c0(v, &v->pos, &v->size);
        dirty = true;
    }
    void SetPosition(const UnkMinimapVec3& position) { fn_710020a4c4(node, position); }
    void SetScale(const CVector2D& scale) {
        fn_710020a5a0(reinterpret_cast<UnkStruct_710020a5a0*>(node), &scale);
    }
    void SetViewSize(const CVector2D& size) {
        UnkMinimapView* v = view;
        v->size = size;
        fn_71001c36c0(v, &v->pos, &v->size);
        dirty = true;
    }
};
static_assert(__builtin_offsetof(UnkBossPicture_le10d80, view) == 0x178, "layout");

static UnkGuiLabel* s_count_title asm("g_unk_71727c0888");
static UnkGuiLabel* s_count asm("g_unk_71727c0890");
static UnkGuiLabel* s_time_title asm("g_unk_71727c0898");
static UnkGuiLabel* s_time asm("g_unk_71727c08a0");
static UnkGuiLabel* s_difference asm("g_unk_71727c08a8");
static UnkGuiLabel* s_difference_title asm("g_unk_71727c08b0");
static UnkGuiLabel* s_boss_title asm("g_unk_71727c08d8");
static UnkGuiLabel* s_boss_name asm("g_unk_71727c08e0");
static UnkBossPicture_le10d80* s_boss_picture asm("g_unk_71727c08e8");
static UnkGuiLabel* s_energy asm("g_unk_71727c08f0");
static UnkGuiLabel* s_missiles asm("g_unk_71727c08f8");
static UnkGuiLabel* s_power_bombs asm("g_unk_71727c0900");

struct UnkModes_le10d80 {
    u8 pad_0x0[0xb8];
    bool boss_rush;  // 0xb8
    u8 pad_0xb9;
    bool field_0xba;
};

struct UnkPage_le10d80 {
    UnkGuiLabel* text;
    UnkGuiLabel* number;
    u32 field_0x10;
    u32 field_0x14;
};

struct UnkPagesOwner_le10d80 {
    u8 pad_0x0[0x10];
    UnkGuiDisplayObject* container;
};

struct UnkLoadingScreen_le10d80 {
    s32 state;
    u8 pad_0x4[0xc];
    UnkPagesOwner_le10d80* owner;  // 0x10
    u8 pad_0x18[0x18];
    UnkPage_le10d80 pages[16];  // 0x30
    u32 page_count;             // 0x1b0
    u32 page;                   // 0x1b4
    u32 field_0x1b8;
    u32 field_0x1bc;
    u32 field_0x1c0;
    nn::os::MutexType mutex;  // 0x1c8
    u8 pad_0x1e8[4];
    bool field_0x1ec;
    f32 time;                 // 0x1f0
    u32 boss_count;           // 0x1f4
    u32 field_0x1f8;
    f32 best_time;            // 0x1fc
    bool after_boss;          // 0x200
    f32 energy;               // 0x204
    f32 max_energy;           // 0x208
    f32 missiles;             // 0x20c
    f32 max_missiles;         // 0x210
    f32 power_bombs;          // 0x214
    f32 max_power_bombs;      // 0x218
    u32 boss;                 // 0x21c
};
static_assert(__builtin_offsetof(UnkLoadingScreen_le10d80, page_count) == 0x1b0, "layout");
static_assert(__builtin_offsetof(UnkLoadingScreen_le10d80, mutex) == 0x1c8, "layout");
static_assert(__builtin_offsetof(UnkLoadingScreen_le10d80, field_0x1ec) == 0x1ec, "layout");
static_assert(__builtin_offsetof(UnkLoadingScreen_le10d80, boss) == 0x21c, "layout");

struct UnkLabelView_le10d80 {
    u8 pad_0x0[0x13c];
    s32 depth;  // 0x13c
    u8 pad_0x140[0x46];
    bool field_0x186;
};

struct UnkLabelColor_le10d80 {
    f32 r, g, b, a;
    UnkLabelColor_le10d80(f32 r_, f32 g_, f32 b_, f32 a_) : r(r_), g(g_), b(b_), a(a_) {}
};

// A label text built from narrow or UTF-32 characters.
struct UnkText_le10d80 {
    UnkGuiText text;
    explicit UnkText_le10d80(const char* str) { fn_7100066b38(reinterpret_cast<UnkWideStr_0x20*>(this), str); }
    explicit UnkText_le10d80(const char32_t* str) { fn_7100066a50(this, str); }
    ~UnkText_le10d80() { fn_7100066e44(this); }
};

static inline void Assign(UnkDialogText& dst, const UnkDialogText& src) {
    fn_7100066d4c(reinterpret_cast<UnkLayoutText*>(&dst), reinterpret_cast<const UnkLayoutText*>(&src));
}

static inline const UnkGuiText& AsGuiText(const UnkDialogText& text) {
    return reinterpret_cast<const UnkGuiText&>(text);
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

static inline UnkGuiLabel* NewLabel() {
    auto* label = static_cast<UnkGuiLabel*>(AllocateObject(0x340, 0xc));
    fn_71011ebdb4(reinterpret_cast<UnkStruct_71011ebdb4*>(label));
    return label;
}

// Names the label and adds it to the GUI root.
static inline void AddLabel(UnkGuiRoot* root, UnkGuiDisplayObject* object, const CStrId& name) {
    object->vf_0x18();
    auto* v = reinterpret_cast<UnkTunableLabelView_b0266*>(object);
    v->name = name;
    if (!v->field_0x187 &&
        (v->field_0x188 || v->field_0x184 ||
         (fn_71011cde14(object)->field_0x3c && (fn_71011ceac0(object) || fn_71011ceb34(object)))))
        fn_71011b5598(root, object);
}

static inline void SetUp(UnkGuiLabel* label, const char* font_name) {
    fn_71011d0088(label, false);
    fn_71011eec50(label, 1.0f);
    CStrId font(font_name, true);
    CLabel_SetFont(label, font);
}

static inline void SetLayout(UnkGuiLabel* label, u32 anchor, u32 mode) {
    fn_71011ed018(label, anchor);
    fn_71011ed084(label, mode);
}

static inline void AddToMenu(UnkGuiLabel* label) {
    fn_71011d968c(g_unk_717271e8f8->root_object, label);
}

static inline void SetDepth(UnkGuiLabel* label) {
    auto* view = reinterpret_cast<UnkLabelView_le10d80*>(label);
    view->depth = -30001;
    view->field_0x186 = true;
}

static inline void Start(UnkGuiLabel* label) {
    fn_71011cde44(label, 3);
    label->vf_0xa0();
    label->field_0x2f8 = 3;
}

static inline void SetColor(UnkGuiLabel* label, const UnkLabelColor_le10d80& color) {
    unk_gui::fn_71011cfc24(label, reinterpret_cast<const unk_gui::UnkColor&>(color), 1);
}

static inline void SetShown(UnkGuiLabel* const& label, bool shown) {
    fn_71011cdce8(label, shown);
    fn_71011cdc30(label, shown);
}

// Hides the label, sets its text and shows it again.
static inline void SetLabel(UnkGuiLabel*& label, const UnkGuiText& text) {
    SetShown(label, false);
    fn_71011ec468(label, text, false);
    SetShown(label, true);
}

static inline void Place(UnkGuiLabel* label, const CVector2D& position) {
    fn_71011cde64(label, &position, 1, 1);
}

static inline u32 ClampSeconds(u32 seconds) {
    if (seconds > 359999)
        seconds = 359999;
    return seconds;
}

static inline void AddPageLabel(UnkLoadingScreen_le10d80* self, UnkGuiLabel* label) {
    fn_71011d968c(self->owner ? self->owner->container : nullptr, label);
}

void fn_7100e10d80(UnkLoadingScreen_le10d80* self) {
    UnkMutexLock lock(&self->mutex);
    if (self->state != 0)
        return;
    const auto* modes = reinterpret_cast<const UnkModes_le10d80*>(g_unk_71726bc570);
    if (modes->boss_rush) {
        char buf[0x80];

        if (!modes->field_0xba) {
            if (self->after_boss) {
                {
                    {
                        UnkGuiRoot* root = g_unk_717271e8f8;
                        CStrId id("LoadingBossRush_BossesCountDesc", true);
                        UnkGuiLabel* label = NewLabel();
                        if (label)
                            AddLabel(root, label, id);
                        s_count_title = label;
                    }
                    UnkGuiLabel* label = s_count_title;
                    SetUp(label, "digital_medium");
                    SetLayout(label, 0, 1);
                    AddToMenu(label);
                    SetDepth(label);
                    Start(label);
                    const UnkLabelColor_le10d80 color(1.0f, 1.0f, 1.0f, 1.0f);
                    SetColor(label, color);
                    SetShown(label, false);
                    fn_71011ec468(label, UnkText_le10d80(g_unk_7101648678).text, false);
                    Place(label, g_unk_7101aa9bd0);
                    SetShown(label, true);
                }
                {
                    {
                        UnkGuiRoot* root = g_unk_717271e8f8;
                        CStrId id("LoadingBossRush_BossesCountValue", true);
                        UnkGuiLabel* label = NewLabel();
                        if (label)
                            AddLabel(root, label, id);
                        s_count = label;
                    }
                    UnkGuiLabel* label = s_count;
                    SetUp(label, "digital_occmedium");
                    SetLayout(label, 0, 1);
                    AddToMenu(label);
                    SetDepth(label);
                    Start(label);
                    const UnkLabelColor_le10d80 color(0.44787085f, 0.8433697f, 0.9075472f, 1.0f);
                    SetColor(label, color);
                    sprintf(buf, "%u", self->boss_count);
                    UnkText_le10d80 text(buf);
                    SetShown(label, false);
                    fn_71011ec468(label, text.text, false);
                    Place(label, g_unk_7101aa9bd8);
                    SetShown(label, true);
                }
            }
            {
                {
                    UnkGuiRoot* root = g_unk_717271e8f8;
                    CStrId id("LoadingBossRush_CurrentTimeDesc", true);
                    UnkGuiLabel* label = NewLabel();
                    if (label)
                        AddLabel(root, label, id);
                    s_time_title = label;
                }
                UnkGuiLabel* label = s_time_title;
                SetUp(label, "digital_medium");
                SetLayout(label, 0, 1);
                AddToMenu(label);
                SetDepth(label);
                Start(label);
                const UnkLabelColor_le10d80 color(1.0f, 1.0f, 1.0f, 1.0f);
                SetColor(label, color);
                SetShown(label, false);
                fn_71011ec468(label, UnkText_le10d80(self->after_boss ? g_unk_7101648744 : g_unk_7101648324).text, false);
                Place(label, g_unk_7101aa9be0);
                SetShown(label, true);
            }
            {
                {
                    UnkGuiRoot* root = g_unk_717271e8f8;
                    CStrId id("LoadingBossRush_CurrentTimeValue", true);
                    UnkGuiLabel* label = NewLabel();
                    if (label)
                        AddLabel(root, label, id);
                    s_time = label;
                }
                UnkGuiLabel* label = s_time;
                SetUp(label, "digital_occmedium");
                SetLayout(label, 0, 1);
                AddToMenu(label);
                SetDepth(label);
                Start(label);
                const UnkLabelColor_le10d80 color(0.44787085f, 0.8433697f, 0.9075472f, 1.0f);
                SetColor(label, color);
                UnkHms hms;
                fn_7100081040(ClampSeconds((u32)self->time), &hms);
                sprintf(buf, "%02u:%02u:%02u", hms.hours, hms.minutes, hms.seconds);
                UnkText_le10d80 text(buf);
                SetShown(label, false);
                fn_71011ec468(label, text.text, false);
                Place(label, g_unk_7101aa9be8);
                SetShown(label, true);
            }
            if (self->best_time > 0.0f) {
                const s32 difference = (s32)self->time - (s32)self->best_time;
                UnkHms hms;
                fn_7100081040(ClampSeconds(difference < 0 ? -difference : difference), &hms);
                if (difference > 0)
                    sprintf(buf, "{c2} +%02u:%02u:%02u{c0}", hms.hours, hms.minutes, hms.seconds);
                else if (difference >= 0)
                    sprintf(buf, "{c0} +%02u:%02u:%02u{c0}", hms.hours, hms.minutes, hms.seconds);
                else
                    sprintf(buf, "{c4} -%02u:%02u:%02u{c0}", hms.hours, hms.minutes, hms.seconds);

                {
                    {
                        UnkGuiRoot* root = g_unk_717271e8f8;
                        CStrId id("LoadingBossRush_DiffTimeValue", true);
                        UnkGuiLabel* label = NewLabel();
                        if (label)
                            AddLabel(root, label, id);
                        s_difference = label;
                    }
                    UnkGuiLabel* label = s_difference;
                    SetUp(label, "digital_occhefty");
                    SetLayout(label, 0, 1);
                    AddToMenu(label);
                    UnkText_le10d80 text(buf);
                    const UnkLabelColor_le10d80 color(1.0f, 1.0f, 1.0f, 1.0f);
                    SetColor(label, color);
                    SetShown(label, false);
                    SetDepth(label);
                    Start(label);
                    Place(label, g_unk_7101aa9bf0);
                    SetShown(label, true);
                }
                {
                    {
                        UnkGuiRoot* root = g_unk_717271e8f8;
                        CStrId id("LoadingBossRush_DiffTimeDesc", true);
                        UnkGuiLabel* label = NewLabel();
                        if (label)
                            AddLabel(root, label, id);
                        s_difference_title = label;
                    }
                    UnkGuiLabel* label = s_difference_title;
                    SetUp(label, "digital_medium");
                    SetLayout(label, 0, 1);
                    SetShown(label, false);
                    AddToMenu(label);
                    const UnkLabelColor_le10d80 color(1.0f, 1.0f, 1.0f, 1.0f);
                    SetColor(label, color);
                    SetDepth(label);
                    Start(label);
                    Place(label, g_unk_7101aa9bf8);
                    SetShown(label, true);
                }
                const s32 language = fn_710119c9f4(Language());
                switch (language) {
                default: {
                    // The title, an opening brace and the time on the title's label, nothing on the other.
                    UnkText_le10d80 time(buf);
                    static const CStrId key("GUI_BOSSRUSH_LOADING_TIME_DIFFERENCE", true);
                    UnkDialogText title = fn_710119d040(Language(), key);
                    Assign(title, fn_71000670d0(g_unk_7101648724, title));
                    Assign(title, fn_71000670a0(title, time.text));
                    SetLabel(s_difference_title, AsGuiText(title));
                    SetShown(s_difference, false);
                    fn_71011ec468(s_difference,
                                  UnkText_le10d80(reinterpret_cast<const char32_t*>(g_unk_7101648434)).text, false);
                    SetShown(s_difference, true);
                    break;
                }
                case 10:
                case 11:
                case 12:
                case 13:
                case 14: {
                    // The title and the time on labels of their own.
                    static const CStrId key("GUI_BOSSRUSH_LOADING_TIME_DIFFERENCE", true);
                    UnkDialogText title = fn_710119d040(Language(), key);
                    SetLabel(s_difference_title, AsGuiText(title));
                    UnkText_le10d80 time(buf);
                    SetLabel(s_difference, time.text);
                    switch (language) {
                    case 10: Place(s_difference, g_unk_7101aa9b80); break;
                    case 11: Place(s_difference, g_unk_7101aa9b88); break;
                    case 12: Place(s_difference, g_unk_7101aa9b90); break;
                    case 13: Place(s_difference, g_unk_7101aa9b98); break;
                    case 14: Place(s_difference, g_unk_7101aa9ba0); break;
                    }
                    break;
                }
                }
            }
        }

        {
            {
                UnkGuiRoot* root = g_unk_717271e8f8;
                CStrId id("BossRush_AfterBoss_BossTitleLabel", true);
                UnkGuiLabel* label = NewLabel();
                if (label)
                    AddLabel(root, label, id);
                s_boss_title = label;
            }
            UnkGuiLabel* label = s_boss_title;
            SetUp(label, "digital_medium");
            SetShown(label, false);
            SetDepth(label);
            SetLayout(label, 2, 1);
            AddToMenu(label);
            Start(label);
            const UnkLabelColor_le10d80 color(1.0f, 1.0f, 1.0f, 1.0f);
            SetColor(label, color);
            SetShown(label, false);
            fn_71011ec468(label, UnkText_le10d80(g_unk_7101648898).text, false);
            SetShown(label, true);
        }
        {
            {
                UnkGuiRoot* root = g_unk_717271e8f8;
                CStrId id("BossRush_AfterBoss_BossNameLabel", true);
                UnkGuiLabel* label = NewLabel();
                if (label)
                    AddLabel(root, label, id);
                s_boss_name = label;
            }
            UnkGuiLabel* label = s_boss_name;
            SetUp(label, "digital_medium");
            SetShown(label, false);
            SetDepth(label);
            SetLayout(label, 2, 0);
            AddToMenu(label);
            Start(label);
            const UnkLabelColor_le10d80 color(0.44787085f, 0.8433697f, 0.9075472f, 1.0f);
            SetColor(label, color);
            SetShown(label, false);
            fn_71011ecfbc(label,
                          *reinterpret_cast<const base::global::CStrId*>(fn_7100ddb6b0(self->boss, false)));
            SetShown(label, true);
        }
        {
            const CVector2D* title_position = &g_unk_7101aa9c00[0];
            const CVector2D* name_position = &g_unk_7101aa9c00[1];
            if (!self->field_0x1ec) {
                title_position = !self->after_boss ? &g_unk_7101aa9c00[2] : &g_unk_7101aa9c00[0];
                name_position = !self->after_boss ? &g_unk_7101aa9c00[3] : &g_unk_7101aa9c00[1];
            }
            Place(s_boss_title, *title_position);
            Place(s_boss_name, *name_position);
        }
        if (!s_boss_picture) {
            const CFilePathStrId path = fn_7100ddb670();
            UnkBossPicture_le10d80* picture;
            {
                UnkRenderManager* render = g_unk_7101d47300;
                UnkQuadNode_ovb0259* created = nullptr;
                fn_710035d9e0(render->field_0x218, &path, &created, &CStrId::Empty());
                fn_7100219ae0(render, reinterpret_cast<UnkSceneNode*>(created), 3);
                picture = reinterpret_cast<UnkBossPicture_le10d80*>(created);
            }
            s_boss_picture = picture;
            fn_710020ac34(reinterpret_cast<UnkToggle*>(picture->node), true);
            fn_71001c3770(picture->view, 0);
            fn_710020ad90(picture->node, -30001);
            fn_710019c564(*reinterpret_cast<void**>(&picture->view->unk_0x0[0x78]), 1.0f, 1.0f, 1.0f, 1.0f);
            picture->SetViewPos({0.0f, 0.0f});
            picture->SetViewSize({1.0f, 1.0f});
            const f32 height = fn_7100132fb0() * 0.28444445f;
            const CVector2D scale = {0.04f, height};
            picture->SetScale(scale);
            if (self->field_0x1ec) {
                // Lower down, beside the title.
                UnkMinimapVec3 position;
                position.y = -0.337f;
                position.x = -0.9f;
                position.z = 0.0f;
                picture->SetPosition(position);
            } else {
                picture->SetPosition(UnkMinimapVec3(-0.9f, 0.2f, 0.0f));
            }
        }

        {
            {
                UnkGuiRoot* root = g_unk_717271e8f8;
                CStrId id("LoadingBossRush_SamusStatsEnergy", true);
                UnkGuiLabel* label = NewLabel();
                if (label)
                    AddLabel(root, label, id);
                s_energy = label;
            }
            UnkGuiLabel* label = s_energy;
            SetUp(label, "digital_occhefty");
            SetLayout(label, 0, 1);
            AddToMenu(label);
            SetDepth(label);
            Start(label);
            const UnkLabelColor_le10d80 color(1.0f, 1.0f, 1.0f, 1.0f);
            SetColor(label, color);
            sprintf(buf, "%.0f/%.0f", self->energy, self->max_energy);
            UnkText_le10d80 text(buf);
            SetShown(label, false);
            fn_71011ec468(label, text.text, false);
            if (self->field_0x1ec) {
                const CVector2D offset = {0.0f, -0.478f};
                Place(label, g_unk_7101aa9c20 + offset);
            } else {
                Place(label, g_unk_7101aa9c20);
            }
            SetShown(label, true);
        }
        {
            {
                UnkGuiRoot* root = g_unk_717271e8f8;
                CStrId id("LoadingBossRush_SamusStatsMissiles", true);
                UnkGuiLabel* label = NewLabel();
                if (label)
                    AddLabel(root, label, id);
                s_missiles = label;
            }
            UnkGuiLabel* label = s_missiles;
            SetUp(label, "digital_occhefty");
            SetLayout(label, 0, 1);
            AddToMenu(label);
            SetDepth(label);
            Start(label);
            const UnkLabelColor_le10d80 color(1.0f, 1.0f, 1.0f, 1.0f);
            SetColor(label, color);
            sprintf(buf, "%.0f/%.0f", self->missiles, self->max_missiles);
            UnkText_le10d80 text(buf);
            SetShown(label, false);
            fn_71011ec468(label, text.text, false);
            if (self->field_0x1ec) {
                const CVector2D offset = {0.0f, -0.478f};
                Place(label, g_unk_7101aa9c28 + offset);
            } else {
                Place(label, g_unk_7101aa9c28);
            }
            SetShown(label, true);
        }
        {
            {
                UnkGuiRoot* root = g_unk_717271e8f8;
                CStrId id("LoadingBossRush_SamusStatsPowerbombs", true);
                UnkGuiLabel* label = NewLabel();
                if (label)
                    AddLabel(root, label, id);
                s_power_bombs = label;
            }
            UnkGuiLabel* label = s_power_bombs;
            SetUp(label, "digital_occhefty");
            SetLayout(label, 0, 1);
            AddToMenu(label);
            SetDepth(label);
            Start(label);
            const UnkLabelColor_le10d80 color(1.0f, 1.0f, 1.0f, 1.0f);
            SetColor(label, color);
            sprintf(buf, "%.0f/%.0f", self->power_bombs, self->max_power_bombs);
            UnkText_le10d80 text(buf);
            SetShown(label, false);
            fn_71011ec468(label, text.text, false);
            if (self->field_0x1ec) {
                const CVector2D offset = {0.0f, -0.478f};
                Place(label, g_unk_7101aa9c30 + offset);
            } else {
                Place(label, g_unk_7101aa9c30);
            }
            SetShown(label, true);
        }
    }

    for (int i = 0; i < 16; i++) {
        if (i < self->page_count) {
            UnkGuiLabel* label = self->pages[i].text;
            AddPageLabel(self, label);
            fn_71011cdce8(label, true);
            fn_71011cdc30(label, false);
        }
        if (i < self->page_count && self->page_count > 1) {
            UnkGuiLabel* label = self->pages[i].number;
            AddPageLabel(self, label);
            wchar_t buf[0x80];
            swprintf(buf, 0x80, g_unk_7101648908, 0x182e, i + 1, self->page_count, 0x1832);
            fn_71011ec468(label, UnkText_le10d80(reinterpret_cast<const char32_t*>(buf)).text, false);
            fn_71011cdce8(label, true);
            fn_71011cdc30(label, false);
        }
    }

    self->page = 0;
    if (self->page_count != 0) {
        fn_71011cdc30(self->pages[0].text, true);
        fn_71011cfba8(self->pages[0].text, 0.0f);
        self->field_0x1b8 = self->pages[0].field_0x10;
        self->field_0x1bc = self->field_0x1c0;
        fn_71011cdc30(self->pages[0].number, true);
        fn_71011cfba8(self->pages[0].number, 0.0f);
    } else {
        self->field_0x1b8 = 0;
    }
}
