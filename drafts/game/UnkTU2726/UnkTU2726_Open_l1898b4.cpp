// Unit 2726 (gui/scripts/msemenu_ingame.lua): the in-game menu's quit step. In boss rush it shows the rewards
// screen; otherwise it raises the confirm prompt (setting the scene and music up the first time), shows the
// matching label and tints the fade screen. Names and layouts are placeholders.
#include <new>

#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "engine/scene/UnkToggle.h"
#include "game/CBossAIComponent.h"
#include "game/GUI/CLabel.h"
#include "game/GUI/CPopUpComposition.h"
#include "game/UnkGameManager.h"
#include "game/UnkGuiDisplayObject.h"
#include "game/UnkMusicMode.h"
#include "game/UnkTU0.h"
#include "game/UnkTU223.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2578.h"
#include "game/sound/CMusicManager.h"
#include "game/sound/CMusicManager/CTunableMusicManager.h"
#include "../../../src/game_s7/UnkGuiS7.h"
#include "types.h"

using base::global::CRntString;
using base::global::CStrId;

struct UnkMenu_l1898b4 {
    u8 pad_0x0[0x2b8];
    f32 field_0x2b8;
};
void fn_7101189cdc(UnkMenu_l1898b4* self);
void fn_7101189e6c(UnkMenu_l1898b4* self);

struct UnkRush_b0195;
void fn_7100dcd070(UnkRush_b0195* self);
u32 fn_7100dcc0c8(char* p0, u32 p1);
void fn_7100fdd250(UnkMgr_0xf18* manager, u32 kind, f32 time);
char* fn_710118fd20(char* p0);
char* fn_710118fd24(char* p0);
struct UnkMapCallback_ovb0090;
struct UnkGuiComposition_ovb0090;

struct UnkModes_l1898b4 {
    u8 pad_0x0[0xb8];
    bool field_0xb8;
    u8 pad_0xb9;
    bool field_0xba;
    bool field_0xbb;
};

static inline UnkModes_l1898b4* Modes() {
    return reinterpret_cast<UnkModes_l1898b4*>(g_unk_71726bc570);
}

struct UnkPromptHolder_l1898b4 {
    u8 pad_0x0[0x10];
    UnkGuiDisplayObject* prompt;
};
struct UnkGame_l1898b4 {
    u8 pad_0x0[0x2258];
    UnkPromptHolder_l1898b4* holder;
};

struct UnkPromptCallback_l1898b4 {
    void* owner;
    char* (*fn)(char*);
};

struct UnkSceneState_l1898b4 {
    u8 pad_0x0[0x11c];
    f32 field_0x11c;
};

struct UnkMenuItem_l1898b4 {
    u8 pad_0x0[0x18];
    UnkToggle toggle;
};

struct UnkCamera_l1898b4 {
    u8 pad_0x0[0xf8];
    f32 x, y, z;
};
struct UnkCameraHolder_l1898b4 {
    u8 pad_0x0[0x78];
    UnkCamera_l1898b4* camera;
};
struct UnkWorld_l1898b4 {
    u8 pad_0x0[0x178];
    UnkCameraHolder_l1898b4* holder;
};

struct UnkMenuTexts_l1898b4 {
    CStrId text;
    CStrId back;
    CStrId accept;
    u8 pad_0x18[0x70 - 0x18];
    UnkGuiDisplayObject* labels[2];
    UnkMenuItem_l1898b4* item;
};
extern UnkMenuTexts_l1898b4 g_unk_7172a0b870 __attribute__((visibility("hidden")));
extern char32_t g_unk_7172a0b880[] __attribute__((visibility("hidden")));
extern char32_t g_unk_7172a0b888[] __attribute__((visibility("hidden")));

struct UnkGuiPair_l1898b4 {
    UnkWorld_l1898b4* world;
    UnkMenuItem_l1898b4* item;
};
extern UnkGuiPair_l1898b4 g_unk_7172a0b8f0 __attribute__((visibility("hidden")));
extern UnkMenuItem_l1898b4* g_unk_7172a0b8f8 __attribute__((visibility("hidden")));
extern UnkGuiDisplayObject* g_unk_7172a0b8e0 __attribute__((visibility("hidden")));
extern CRntString g_unk_7172a0b978 __attribute__((visibility("hidden")));

struct UnkColor4_l1898b4 {
    f32 r, g, b, a;
    UnkColor4_l1898b4(f32 r_, f32 g_, f32 b_, f32 a_) : r(r_), g(g_), b(b_), a(a_) {}
};
struct UnkColorStore_l1898b4 {
    f32 r, g, b, a;
};
extern UnkColorStore_l1898b4 g_unk_7172a0b7f8;
extern UnkColorStore_l1898b4 g_unk_710164d1cc;

static inline UnkStruct_0x128* Scene() {
    if (!g_unk_7101d47320) {
        auto* state = static_cast<UnkStruct_0x128*>(AllocateObject(0x150, 0x3f));
        fn_7100ef3494(state);
        g_unk_7101d47320 = state;
    }
    return g_unk_7101d47320;
}

static inline UnkSceneState_l1898b4* SceneState() {
    return reinterpret_cast<UnkSceneState_l1898b4*>(Scene());
}

static inline void* Music() {
    if (!g_unk_71726bc560) {
        void* music = AllocateObject(0xf18, 0x3f);
        fn_7100fd3804(music);
        g_unk_71726bc560 = static_cast<UnkMgr_0xf18*>(music);
    }
    return g_unk_71726bc560;
}

// Saves the fade screen's colour and turns it black, once (while the saved colour is still the default).
static void DarkenFadeScreen(UnkGuiDisplayObject* prompt) {
    UnkColorStore_l1898b4& color = g_unk_7172a0b7f8;
    if (color.a == g_unk_710164d1cc.a) {
        UnkGuiDisplayObject* fade;
        {
            CStrId name("FadeScreen", true);
            fade = fn_71011d98ec(prompt, name.data->Key());
        }
        if (fade && fn_710009d50c(fade->GetClass(), fn_71011f6890())) {
            color = *reinterpret_cast<UnkColorStore_l1898b4*>(fade->field_0xa0);
            UnkColor4_l1898b4 black(0.0f, 0.0f, 0.0f, 1.0f);
            unk_gui::fn_71011cfc24(fade, reinterpret_cast<const unk_gui::UnkColor&>(black), true);
        }
    }
}

void fn_71011898b4(UnkMenu_l1898b4* self) {
    if (Modes()->field_0xb8) {
        if (!Modes()->field_0xbb) {
            fn_7101189e6c(self);
            return;
        }
        fn_7101189cdc(self);
        fn_7100dcd070(reinterpret_cast<UnkRush_b0195*>(Modes()));
        fn_7100deac9c(g_unk_7101d47310, CRntString("BOSSRUSHREWARDS"));
        return;
    }

    UnkMusicMode mode;
    UnkPromptHolder_l1898b4* holder =reinterpret_cast<UnkGame_l1898b4*>(g_unk_7101d47310)->holder;
    if (!holder)
        return;
    UnkGuiDisplayObject* prompt = holder->prompt;
    if (!prompt)
        return;
    fn_71011cdce8(prompt, true);

    if (self->field_0x2b8 < 0.0f) {
        if (!fn_7100f00a24(Scene(), 0x4c)) {
            fn_7100f003e8(Scene(), -2002);
            fn_7100f01838(Scene(), 0x4c);
            SceneState()->field_0x11c = 0.0f;
        }
        self->field_0x2b8 = 1.5f;
        void* music = Music();
        mode.kind = 6;
        fn_7100fd90d8(-1.0f, -1.0f, music, &g_unk_7172a0b978, 6, &mode, 0, 0, nullptr);
        fn_7100fdd250(static_cast<UnkMgr_0xf18*>(Music()), 0, 0.0f);
    }

    UnkPromptCallback_l1898b4 accept = {self, fn_710118fd20};
    UnkPromptCallback_l1898b4 back = {self, fn_710118fd24};
    UnkMenuTexts_l1898b4& texts = g_unk_7172a0b870;
    CPopUpComposition_ShowAcceptBackPrompt(reinterpret_cast<UnkGuiComposition_ovb0090*>(prompt), &texts.text,
                                           &texts.accept, &texts.back,
                                           reinterpret_cast<const UnkMapCallback_ovb0090*>(&accept),
                                           reinterpret_cast<const UnkMapCallback_ovb0090*>(&back), 0, 0.0f);
    fn_71011cdce8(texts.labels[0], true);
    fn_71011cdc30(texts.labels[0], true);
    fn_71011cdce8(texts.labels[1], true);
    fn_71011cdc30(texts.labels[1], true);

    UnkMenuItem_l1898b4* item = texts.item;
    if (!item->toggle.flag_0xf9 && !g_unk_7172a0b8f8->toggle.flag_0xf9) {
        fn_710020ac34(&item->toggle, true);
        UnkGuiPair_l1898b4& pair = g_unk_7172a0b8f0;
        fn_710020ac34(&pair.item->toggle, false);
        UnkCamera_l1898b4* camera = pair.world->holder->camera;
        fn_710019c564(camera, camera->x, camera->y, camera->z, 0.0f);
    }

    UnkModes_l1898b4* modes = Modes();
    const char32_t* text = g_unk_7172a0b880;
    if (modes->field_0xb8) {
        if (modes->field_0xbb || modes->field_0xba)
            text = g_unk_7172a0b888;
        else if (fn_7100dcc0c8(reinterpret_cast<char*>(modes), static_cast<u32>(-1)) & 1)
            text = text + 2;
    }
    fn_71011ecfbc(g_unk_7172a0b8e0, text);
    DarkenFadeScreen(prompt);
}
