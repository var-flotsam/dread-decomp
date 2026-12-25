// Unit 2726 (gui/scripts/msemenu_ingame.lua): the in-game menu opens its pause state: it fades the music,
// clears the player's flag, darkens the fade screen and, in the main menu mode, starts the effect player once.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "base/math/UnkZeroVector3.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CBossAIComponent.h"
#include "game/UnkGameManager.h"
#include "game/UnkGuiDisplayObject.h"
#include "game/UnkMask.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2656.h"
#include "game/UnkTU2726.h"
#include "game/sound/CMusicManager.h"
#include "game/sound/CMusicManager/CTunableMusicManager.h"
#include "../../game_s7/UnkGuiS7.h"
#include "types.h"

using base::global::CRntString;
using base::global::CStrId;

inline const UnkMask& UnkMaskNone4() {
    static UnkMask s asm("g_unk_71727bdf70");
    return s;
}
inline const UnkMask& UnkMaskAll4() {
    static UnkMask s asm("g_unk_71727bdf60")(~UnkMaskNone4().bits & 0xf);
    return s;
}

struct UnkPlayerFlags_l18a5c4 {
    u8 pad_0x0[0x114];
    u8 field_0x114;
    u8 pad_0x115[7];
    u8 field_0x11c;
};
struct UnkPlayerLink_l18a5c4 {
    u8 pad_0x0[0x50];
    UnkPlayerFlags_l18a5c4* flags;
};
struct UnkPlayerView_l18a5c4 {
    u8 pad_0x0[0x228];
    UnkPlayerLink_l18a5c4* link;
};

struct UnkPromptHolder_l18a5c4 {
    u8 pad_0x0[0x10];
    UnkGuiDisplayObjectContainer* prompt;
};
struct UnkGame_l18a5c4 {
    u8 pad_0x0[0x2258];
    UnkPromptHolder_l18a5c4* holder;
};

struct UnkMenuPause_l18a5c4 {
    u8 pad_0x0[0x2bc];
    bool started;
};

struct UnkColor4_l18a5c4 {
    f32 r, g, b, a;
    UnkColor4_l18a5c4(f32 r_, f32 g_, f32 b_, f32 a_) : r(r_), g(g_), b(b_), a(a_) {}
};
struct UnkColorStore_l1898b4 {
    f32 r, g, b, a;
};
extern UnkColorStore_l1898b4 g_unk_710164d1cc;

// Puts the fade screen's saved colour back, once (while the saved colour is not the default).
static void RestoreFadeScreen() {
    UnkColorStore_l1898b4& color = g_unk_7172a0b7f8;
    if (color.a != g_unk_710164d1cc.a) {
        UnkPromptHolder_l18a5c4* holder = reinterpret_cast<UnkGame_l18a5c4*>(g_unk_7101d47310)->holder;
        if (!holder)
            return;
        UnkGuiDisplayObjectContainer* prompt = holder->prompt;
        if (!prompt)
            return;
        UnkGuiDisplayObject* fade;
        {
            CStrId name("FadeScreen", true);
            fade = fn_71011d98ec(prompt, name.data->Key());
        }
        if (fade && fn_710009d50c(fade->GetClass(), fn_71011f6890())) {
            unk_gui::fn_71011cfc24(fade, reinterpret_cast<const unk_gui::UnkColor&>(color), true);
            color = g_unk_710164d1cc;
        }
    }
}

void fn_710118a5c4(UnkMenu_l18a284* self) {
    void* music = g_unk_71726bc560;
    if (!music) {
        music = AllocateObject(0xf18, 0x3f);
        fn_7100fd3804(music);
        g_unk_71726bc560 = static_cast<UnkMgr_0xf18*>(music);
    }
    fn_7100fd7b44(static_cast<UnkMusicMgr_b0019*>(music), UnkMaskAll4(), UnkMaskOf<UnkMusicMaskTag>::All(), 0.5f);

    UnkPlayerFlags_l18a5c4* flags = reinterpret_cast<UnkPlayerView_l18a5c4*>(fn_7100dec788(g_unk_7101d47310))->link->flags;
    if (flags->field_0x11c)
        flags->field_0x114 = 0;

    fn_7101189cdc(self);

    RestoreFadeScreen();

    if (fn_7100deab70(g_unk_7101d47310, CRntString("MAINMENU"))) {
        UnkMenuPause_l18a5c4* menu = reinterpret_cast<UnkMenuPause_l18a5c4*>(self);
        if (!menu->started) {
            menu->started = true;
            void* effects = &g_unk_7101d47310->field_0x1040;
            fn_710105383c(effects);
            fn_7101053968(effects, reinterpret_cast<base::math::Vector3*>(const_cast<base::math::CVector3D*>(&g_unk_710164779c)),
                          reinterpret_cast<base::math::Vector3*>(const_cast<base::math::CVector3D*>(&g_unk_710164779c)), 0.5f, 0.0f, 1.0f);
        }
    }
}
