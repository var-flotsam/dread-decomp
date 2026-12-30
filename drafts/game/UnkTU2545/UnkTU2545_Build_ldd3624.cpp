// Unit 2545: builds the boss rush result screen's display objects once: the labels under their names, the five
// time rows' two labels each, and the two quads behind them.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntString.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/global/timeline/CEvent.h"
#include "base/math/CVector.h"
#include "base/tunable/CTunable.h"
#include "engine/scene/UnkToggle.h"
#include "game/GUI/CLabel.h"
#include "game/UnkGuiDisplayObject.h"
#include "game/UnkGuiLabel.h"
#include "game/UnkGuiRoot.h"
#include "game/UnkMinimapVec3.h"
#include "game/UnkRenderManager.h"
#include "game/UnkTU223.h"
#include "game/UnkTU254.h"
#include "game/UnkTU2744.h"
#include "game/UnkTU2747.h"
#include "game/UnkTU287.h"
#include "game/UnkTU441.h"
#include "types.h"

namespace unk_gui {
struct UnkGuiObj;
struct UnkColor;
void fn_71011cfc24(UnkGuiObj* object, const UnkColor& color, u32 value);
}  // namespace unk_gui

using base::global::CFilePathStrId;
using base::global::CRntString;
using base::global::CStrId;
using base::math::CVector2D;

struct UnkFlow_ldd8540;
void fn_7100dd5ec4(UnkFlow_ldd8540* self);
CFilePathStrId fn_7100ddb4f0(u32 index);
CFilePathStrId fn_7100ddb670();

// The labels' texts.
extern const char32_t* g_unk_7101aa96b8;
extern const char32_t* g_unk_7101aa96c0;
extern const char32_t* g_unk_7101aa96c8;
extern const char32_t* g_unk_7101aa96d0;
extern const char32_t* g_unk_7101aa9710;

struct UnkColor_ldd3624 {
    f32 r, g, b, a;

    UnkColor_ldd3624(f32 red, f32 green, f32 blue, f32 alpha) : r(red), g(green), b(blue), a(alpha) {}
};

// The view a quad shows its texture through.
struct UnkView_ldd3624 {
    u8 pad_0x0[0x78];
    void* layer;  // 0x78
    u8 pad_0x80[0x10];
    CVector2D pos;   // 0x90
    CVector2D size;  // 0x98
};
static_assert(__builtin_offsetof(UnkView_ldd3624, size) == 0x98, "UnkView_ldd3624 layout");

struct UnkQuad_ldd3624 {
    u8 pad_0x0[0x18];
    UnkToggle item;  // 0x18
    u8 pad_0x128[0x50];
    UnkView_ldd3624* view;  // 0x178

    void SetPos(f32 x, f32 y) {
        UnkView_ldd3624* v = view;
        v->pos.x = x;
        v->pos.y = y;
        ViewChanged(v);
    }
    void SetSize(f32 x, f32 y) {
        UnkView_ldd3624* v = view;
        v->size.x = x;
        v->size.y = y;
        ViewChanged(v);
    }
    void ViewChanged(UnkView_ldd3624* v) {
        fn_71001c36c0(reinterpret_cast<UnkMinimapView*>(v), &v->pos, &v->size);
        item.flag_0xfb = true;
    }
    void SetScale(f32 x, f32 y) {
        CVector2D scale;
        scale.x = x;
        scale.y = y;
        fn_710020a5a0(reinterpret_cast<UnkStruct_710020a5a0*>(&item), &scale);
    }
};
static_assert(__builtin_offsetof(UnkQuad_ldd3624, view) == 0x178, "UnkQuad_ldd3624 layout");

struct UnkRow_ldd3624 {
    UnkGuiLabel* label;
    UnkGuiLabel* caption;
    CStrId label_name;
    CStrId caption_name;
    u32 field_0x20;
};
static_assert(sizeof(UnkRow_ldd3624) == 0x28, "UnkRow_ldd3624 layout");

struct UnkResultScreen_ldd3624 {
    u8 pad_0x0[0xc4];
    u32 field_0xc4;
    u8 pad_0xc8[0x8];
    u32 field_0xd0;
    u8 pad_0xd4[0xc];
    bool field_0xe0;
    u8 pad_0xe1[0x3f];
    UnkQuad_ldd3624* field_0x120;
    UnkGuiLabel* field_0x128;
    UnkGuiLabel* field_0x130;
    UnkGuiLabel* field_0x138;
    UnkGuiLabel* field_0x140;
    UnkGuiLabel* field_0x148;
    UnkGuiLabel* field_0x150;
    UnkQuad_ldd3624* field_0x158;
    UnkGuiLabel* field_0x160;
    UnkGuiLabel* field_0x168;
    UnkGuiLabel* field_0x170;
    UnkGuiLabel* field_0x178;
    UnkGuiLabel* field_0x180;
    UnkGuiLabel* field_0x188;
    UnkGuiLabel* field_0x190;
    UnkRow_ldd3624 rows[5];  // 0x198
    u32 row_count;
    u8 pad_0x264[0x4];
    bool field_0x268;  // the objects exist
};
static_assert(__builtin_offsetof(UnkResultScreen_ldd3624, field_0x120) == 0x120, "layout");
static_assert(__builtin_offsetof(UnkResultScreen_ldd3624, rows) == 0x198, "layout");
static_assert(__builtin_offsetof(UnkResultScreen_ldd3624, field_0x268) == 0x268, "layout");

// A label's members that UnkGuiDisplayObject leaves out.
struct UnkLabelState_ldd3624 {
    u8 pad_0x0[0x130];
    CStrId name;  // 0x130
    u8 pad_0x138[0x184 - 0x138];
    bool field_0x184;
    u8 pad_0x185[0x2];
    bool field_0x187;
    bool field_0x188;
};
static_assert(__builtin_offsetof(UnkLabelState_ldd3624, field_0x188) == 0x188, "UnkLabelState_ldd3624 layout");

struct UnkText_ldd3624 {
    UnkGuiText text;

    explicit UnkText_ldd3624(const char32_t* chars) { fn_7100066a50(this, chars); }
    ~UnkText_ldd3624() { fn_7100066e44(this); }
};

static inline UnkGuiLabel* NewLabel() {
    UnkGuiLabel* label = static_cast<UnkGuiLabel*>(AllocateObject(sizeof(UnkGuiLabel), 0xc));
    fn_71011ebdb4(reinterpret_cast<UnkStruct_71011ebdb4*>(label));
    return label;
}

// Names a newly built label, if there is one, and hands it to the root when it is to be shown.
static inline UnkGuiLabel* Register(UnkGuiRoot* root, const CStrId& name, UnkGuiDisplayObject* object) {
    UnkGuiLabel* label = static_cast<UnkGuiLabel*>(object);
    if (!object)
        return nullptr;
    label->vf_0x18();
    UnkLabelState_ldd3624* state = reinterpret_cast<UnkLabelState_ldd3624*>(label);
    state->name = name;
    if (!state->field_0x187 &&
        (state->field_0x188 || state->field_0x184 ||
         (fn_71011cde14(label)->field_0x3c && (fn_71011ceac0(label) || fn_71011ceb34(label)))))
        fn_71011b5598(root, label);
    return label;
}

static inline void SetFont(UnkGuiLabel* label, const char* name) {
    CStrId font(name, true);
    CLabel_SetFont(label, font);
}

static inline void Show(UnkGuiLabel* const& label, bool value) {
    fn_71011cdce8(label, value);
    fn_71011cdc30(label, value);
}

static inline void Prepare(UnkGuiLabel* const& label, const char* font) {
    fn_71011d0088(label, false);
    fn_71011eec50(label, 1.0f);
    SetFont(label, font);
}

static inline void Align(UnkGuiLabel* const& label, u32 horizontal, u32 vertical) {
    fn_71011ed018(label, horizontal);
    fn_71011ed084(label, vertical);
}

static inline void AddToRoot(UnkGuiLabel* const& label) {
    fn_71011d968c(g_unk_717271e8f8->root_object, label);
}

static inline void CallVf78(UnkGuiDisplayObject* object, s32 a, u32 b) {
    void** vtable = *reinterpret_cast<void***>(object);
    reinterpret_cast<void (*)(UnkGuiDisplayObject*, s32, u32)>(vtable[0x78 / 8])(object, a, b);
}

static inline void Finish(UnkGuiLabel* const& label, u32 border) {
    fn_71011cde44(label, 2);
    label->vf_0xa0();
    label->field_0x2f8 = border;
}

static inline void SetColor(UnkGuiLabel* const& label, const UnkColor_ldd3624& color) {
    unk_gui::fn_71011cfc24(reinterpret_cast<unk_gui::UnkGuiObj*>(label),
                           reinterpret_cast<const unk_gui::UnkColor&>(color), 1);
}

static inline void SetText(UnkGuiLabel* label, const char32_t* text) {
    fn_71011ec468(label, UnkText_ldd3624(text).text, false);
}

// A quad for the texture at `path`, added on layer 2.
static inline UnkQuad_ldd3624* CreateQuad(UnkRenderManager* render, const CFilePathStrId& path) {
    UnkQuadNode_ovb0259* created = nullptr;
    fn_710035d9e0(render->field_0x218, &path, &created, &CStrId::Empty());
    fn_7100219ae0(render, reinterpret_cast<UnkSceneNode*>(created), 2);
    return reinterpret_cast<UnkQuad_ldd3624*>(created);
}

void fn_7100dd3624(UnkFlow_ldd8540* flow) {
    UnkResultScreen_ldd3624* self = reinterpret_cast<UnkResultScreen_ldd3624*>(flow);
    if (self->field_0x268)
        fn_7100dd5ec4(flow);

    {
        self->field_0x140 =
            Register(g_unk_717271e8f8, CStrId("BossRush_AfterBoss_DefeatedBossesValue", true), NewLabel());
        UnkGuiLabel* label = self->field_0x140;
        Prepare(label, "digital_occmedium");
        Show(label, false);
        CallVf78(label, -501, 0);
        Align(label, 0, 1);
        AddToRoot(label);
        Finish(label, 3);
        SetColor(label, UnkColor_ldd3624{0.44787085f, 0.8433697f, 0.9075472f, 0.0f});
    }
    {
        self->field_0x128 =
            Register(g_unk_717271e8f8, CStrId("BossRush_AfterBoss_BossTitleLabel", true), NewLabel());
        UnkGuiLabel* label = self->field_0x128;
        Prepare(label, "digital_medium");
        Show(label, false);
        CallVf78(label, -501, 0);
        Align(label, 2, 1);
        AddToRoot(label);
        Finish(label, 3);
        UnkColor_ldd3624 color = {1.0f, 1.0f, 1.0f, 0.0f};
        SetColor(label, color);
        Show(label, false);
        SetText(label, g_unk_7101aa96b8);
        Show(label, true);
    }
    {
        self->field_0x130 =
            Register(g_unk_717271e8f8, CStrId("BossRush_AfterBoss_BossNameLabel", true), NewLabel());
        UnkGuiLabel* label = self->field_0x130;
        Prepare(label, "digital_medium");
        Show(label, false);
        CallVf78(label, -501, 0);
        Align(label, 2, 0);
        AddToRoot(label);
        Finish(label, 3);
        SetColor(label, UnkColor_ldd3624{0.44787085f, 0.8433697f, 0.9075472f, 0.0f});
    }
    {
        self->field_0x138 =
            Register(g_unk_717271e8f8, CStrId("BossRush_AfterBoss_DefeatedBossesDesc", true), NewLabel());
        UnkGuiLabel* label = self->field_0x138;
        Prepare(label, "digital_medium");
        Show(label, false);
        CallVf78(label, -501, 0);
        Align(label, 0, 1);
        AddToRoot(label);
        Finish(label, 3);
        UnkColor_ldd3624 color = {1.0f, 1.0f, 1.0f, 0.0f};
        SetColor(label, color);
        Show(label, false);
        SetText(label, g_unk_7101aa96c0);
        Show(label, true);
    }

    self->field_0x148 =
        Register(g_unk_717271e8f8, CStrId("BossRush_AfterBoss_CurrentTimeValue", true), NewLabel());
    Prepare(self->field_0x148, "digital_occmedium");
    Show(self->field_0x148, false);
    CallVf78(self->field_0x148, -501, 0);
    Align(self->field_0x148, 0, 1);
    AddToRoot(self->field_0x148);
    Finish(self->field_0x148, 3);
    SetColor(self->field_0x148, UnkColor_ldd3624{0.44787085f, 0.8433697f, 0.9075472f, 0.0f});

    {
        self->field_0x150 =
            Register(g_unk_717271e8f8, CStrId("BossRush_AfterBoss_CurrentTimeDesc", true), NewLabel());
        UnkGuiLabel* label = self->field_0x150;
        Prepare(label, "digital_medium");
        Show(label, false);
        CallVf78(label, -501, 0);
        Align(label, 0, 1);
        AddToRoot(label);
        Finish(label, 3);
        UnkColor_ldd3624 color = {1.0f, 1.0f, 1.0f, 0.0f};
        SetColor(label, color);
        Show(label, false);
        SetText(label, self->field_0xe0 ? g_unk_7101aa96d0 : g_unk_7101aa96c8);
        Show(label, true);
    }

    for (u32 i = 0; i < 5; i++) {
        UnkGuiLabel* caption = Register(g_unk_717271e8f8, self->rows[i].caption_name, NewLabel());
        self->rows[i].caption = caption;
        Prepare(caption, "digital_medium");
        Show(caption, false);
        CallVf78(caption, -501, 0);
        Align(caption, 0, 1);
        AddToRoot(caption);
        Finish(caption, 3);
        SetColor(caption, UnkColor_ldd3624{1.0f, 1.0f, 1.0f, 0.0f});

        UnkGuiLabel* label = Register(g_unk_717271e8f8, self->rows[i].label_name, NewLabel());
        self->rows[i].label = label;
        Prepare(label, "digital_occhefty");
        Show(label, false);
        CallVf78(label, -501, 0);
        Align(label, 0, 1);
        AddToRoot(label);
        Finish(label, 3);
        SetColor(label, UnkColor_ldd3624{1.0f, 0.0f, 0.0f, 0.0f});
    }

    self->field_0x178 =
        Register(g_unk_717271e8f8, CStrId("BossRush_BossResultScreen__PressToContinue", true), NewLabel());
    Show(self->field_0x178, true);
    Prepare(self->field_0x178, "digital_medium");
    Align(self->field_0x178, 2, 1);
    fn_71011ec424(self->field_0x178, CRntString(""));
    AddToRoot(self->field_0x178);
    CallVf78(self->field_0x178, -501, 0);
    Finish(self->field_0x178, 0);
    SetColor(self->field_0x178, UnkColor_ldd3624{0.44787085f, 0.8433697f, 0.9075472f, 0.0f});
    fn_71011cdc30(self->field_0x178, false);

    {
        self->field_0x180 =
            Register(g_unk_717271e8f8, CStrId("BossRush_BossResultScreen__PressToQuit", true), NewLabel());
        UnkGuiLabel* label = self->field_0x180;
        Show(label, true);
        Prepare(label, "digital_medium");
        Align(label, 0, 1);
        SetText(label, g_unk_7101aa9710);
        AddToRoot(label);
        CallVf78(label, -501, 0);
        Finish(label, 0);
        SetColor(label, UnkColor_ldd3624{0.44787085f, 0.8433697f, 0.9075472f, 0.0f});
        fn_71011cdc30(label, false);
    }
    {
        self->field_0x188 =
            Register(g_unk_717271e8f8, CStrId("BossRush_BossResultScreen__BestTimeVal", true), NewLabel());
        UnkGuiLabel* label = self->field_0x188;
        Show(label, true);
        Prepare(label, "digital_occhefty");
        Align(label, 0, 1);
        SetText(label, U"");
        AddToRoot(label);
        CallVf78(label, -501, 0);
        Finish(label, 3);
        SetColor(label, UnkColor_ldd3624{1.0f, 1.0f, 1.0f, 0.0f});
        fn_71011cdc30(label, false);
    }
    {
        self->field_0x190 =
            Register(g_unk_717271e8f8, CStrId("BossRush_BossResultScreen__BestTimeDsc", true), NewLabel());
        UnkGuiLabel* label = self->field_0x190;
        Show(label, true);
        Prepare(label, "digital_medium");
        Align(label, 0, 1);
        SetText(label, U"");
        AddToRoot(label);
        CallVf78(label, -501, 0);
        Finish(label, 3);
        SetColor(label, UnkColor_ldd3624{1.0f, 1.0f, 1.0f, 0.0f});
        fn_71011cdc30(label, false);
    }

    if (!self->field_0x120 && self->field_0xd0 < self->field_0xc4) {
        CFilePathStrId path = fn_7100ddb4f0(self->field_0xd0);
        UnkQuad_ldd3624* quad = CreateQuad(g_unk_7101d47300, path);
        self->field_0x120 = quad;
        fn_710020ac34(&quad->item, true);
        fn_71001c3770(reinterpret_cast<UnkMinimapView*>(quad->view), 0);
        fn_710020ad90(&quad->item, -500);
        fn_710019c564(quad->view->layer, 0.0f, 0.0f, 0.0f, 1.0f);
        fn_710020a4c4(&quad->item, UnkMinimapVec3(0.0f, 0.0f, 0.0f));
        quad->SetScale(1.0f, fn_7100132fb0());
        quad->SetPos(0.0f, 0.0f);
        quad->SetSize(0.78125f, 0.87890625f);
    }
    if (!self->field_0x158) {
        CFilePathStrId path = fn_7100ddb670();
        UnkQuad_ldd3624* quad = CreateQuad(g_unk_7101d47300, path);
        self->field_0x158 = quad;
        fn_710020ac34(&quad->item, true);
        fn_71001c3770(reinterpret_cast<UnkMinimapView*>(quad->view), 0);
        fn_710020ad90(&quad->item, -501);
        fn_710019c564(quad->view->layer, 1.0f, 1.0f, 1.0f, 0.0f);
        quad->SetPos(0.0f, 0.0f);
        quad->SetSize(1.0f, 1.0f);
        quad->SetScale(0.04f, fn_7100132fb0() * 0.28444445f);
    }

    if (!self->field_0x160) {
        self->field_0x160 =
            Register(g_unk_717271e8f8, CStrId("BossRush_BossResultScreen_Energy", true), NewLabel());
        Show(self->field_0x160, true);
        Prepare(self->field_0x160, "digital_occhefty");
        Align(self->field_0x160, 0, 1);
        CRntString text("");
        fn_71011ec424(self->field_0x160, text);
        AddToRoot(self->field_0x160);
        CallVf78(self->field_0x160, -501, 0);
        Finish(self->field_0x160, 0);
        SetColor(self->field_0x160, UnkColor_ldd3624{1.0f, 1.0f, 1.0f, 0.0f});
        fn_71011cdc30(self->field_0x160, true);
    }
    if (!self->field_0x168) {
        self->field_0x168 =
            Register(g_unk_717271e8f8, CStrId("BossRush_BossResultScreen_Missiles", true), NewLabel());
        Show(self->field_0x168, true);
        Prepare(self->field_0x168, "digital_occhefty");
        Align(self->field_0x168, 0, 1);
        CRntString text("");
        fn_71011ec424(self->field_0x168, text);
        AddToRoot(self->field_0x168);
        CallVf78(self->field_0x168, -501, 0);
        Finish(self->field_0x168, 0);
        SetColor(self->field_0x168, UnkColor_ldd3624{1.0f, 1.0f, 1.0f, 0.0f});
        fn_71011cdc30(self->field_0x168, true);
    }
    if (!self->field_0x170) {
        self->field_0x170 =
            Register(g_unk_717271e8f8, CStrId("BossRush_BossResultScreen_Powerboms", true), NewLabel());
        Show(self->field_0x170, true);
        Prepare(self->field_0x170, "digital_occhefty");
        Align(self->field_0x170, 0, 1);
        CRntString text("");
        fn_71011ec424(self->field_0x170, text);
        AddToRoot(self->field_0x170);
        CallVf78(self->field_0x170, -501, 0);
        Finish(self->field_0x170, 0);
        SetColor(self->field_0x170, UnkColor_ldd3624{1.0f, 1.0f, 1.0f, 0.0f});
        fn_71011cdc30(self->field_0x170, true);
    }
    self->field_0x268 = true;
}
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
