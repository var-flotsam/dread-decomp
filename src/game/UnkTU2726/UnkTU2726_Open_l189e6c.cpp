// Unit 2726 (gui/scripts/msemenu_ingame.lua): the in-game menu's opening. Hides its widgets, stops the
// game-over videos, puts the fade screen's colour back, mutes sound groups and fades the music.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "base/snd/CSoundSystem.h"
#include "engine/scene/UnkToggle.h"
#include "game/CBossAIComponent.h"
#include "game/UnkGameManager.h"
#include "game/UnkGuiDisplayObject.h"
#include "game/UnkMask.h"
#include "game/UnkTU0.h"
#include "game/UnkTU23.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2578.h"
#include "game/UnkTU2726.h"
#include "game/sound/CMusicManager.h"
#include "game/sound/CMusicManager/CTunableMusicManager.h"
#include "../../../src/game_s7/UnkGuiS7.h"
#include "types.h"

using base::global::CStrId;

void fn_710118a284(UnkMenu_l18a284* self);

// The menu's two labels and its two render items.
struct UnkMenuWidgets_l189e6c {
    UnkGuiDisplayObject* labels[2];
    UnkMenuItem_l187f44* items[2];
};
__attribute__((visibility("hidden"))) extern UnkMenuWidgets_l189e6c g_unk_7172a0b8e0;

struct UnkColorStore_l1898b4 {
    f32 r, g, b, a;
};
extern UnkColorStore_l1898b4 g_unk_710164d1cc;

struct UnkVideoManager_l189e6c {
    u8 pad_0x0[0x11c];
    f32 brightness;
};

struct UnkPlayerFlags_l189e6c {
    u8 pad_0x0[0x114];
    bool field_0x114;
    u8 pad_0x115[7];
    bool field_0x11c;
};
struct UnkPlayerLink_l189e6c {
    u8 pad_0x0[0x50];
    UnkPlayerFlags_l189e6c* flags;
};
struct UnkPlayerView_l189e6c {
    u8 pad_0x0[0x228];
    UnkPlayerLink_l189e6c* link;
};

struct UnkPromptHolder_l189e6c {
    u8 pad_0x0[0x10];
    UnkGuiDisplayObjectContainer* prompt;
};

inline const UnkMask& UnkMaskNone4() {
    static UnkMask s asm("g_unk_71727bdf70");
    return s;
}
inline const UnkMask& UnkMaskAll4() {
    static UnkMask s asm("g_unk_71727bdf60")(~UnkMaskNone4().bits & 0xf);
    return s;
}

static inline UnkVideoManager* VideoManager() {
    if (!g_unk_7101d47320) {
        auto* manager = static_cast<UnkVideoManager*>(AllocateObject(0x150, 0x3f));
        fn_7100ef3494(manager);
        g_unk_7101d47320 = manager;
    }
    return g_unk_7101d47320;
}

static inline UnkMgr_0xf18* MusicManager() {
    if (!g_unk_71726bc560) {
        void* music = AllocateObject(0xf18, 0x3f);
        fn_7100fd3804(music);
        g_unk_71726bc560 = static_cast<UnkMgr_0xf18*>(music);
    }
    return g_unk_71726bc560;
}

static inline void MuteSoundGroups(UnkSoundMgr* sound, UnkMask groups) {
    CSoundSystem_SetGroupsMuted(reinterpret_cast<UnkSoundSystemMasks_ovb0074*>(sound), true, &groups.bits);
}

// Puts the fade screen's saved colour back, once (while the saved colour is not the default).
static void RestoreFadeScreen() {
    UnkColorStore_l1898b4& color = g_unk_7172a0b7f8;
    if (color.a != g_unk_710164d1cc.a) {
        auto* holder = static_cast<UnkPromptHolder_l189e6c*>(g_unk_7101d47310->field_0x2258);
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

void fn_7101189e6c(UnkMenu_l18a284* self) {
    fn_710020ac34(&g_unk_7172a0b8e0.items[0]->toggle, false);
    fn_710020ac34(&g_unk_7172a0b8e0.items[1]->toggle, false);
    fn_71011cdce8(g_unk_7172a0b8e0.labels[0], false);
    fn_71011cdc30(g_unk_7172a0b8e0.labels[0], false);
    fn_71011cdce8(g_unk_7172a0b8e0.labels[1], false);
    fn_71011cdc30(g_unk_7172a0b8e0.labels[1], false);

    fn_7100f011c4(VideoManager(), 0x4c);
    fn_7100f011c4(VideoManager(), 0x4d);
    reinterpret_cast<UnkVideoManager_l189e6c*>(VideoManager())->brightness = 1.0f;
    fn_7100f00714(VideoManager());

    self->field_0x2b8 = -1.0f;

    UnkPlayerFlags_l189e6c* flags =
        reinterpret_cast<UnkPlayerView_l189e6c*>(fn_7100dec788(g_unk_7101d47310))->link->flags;
    if (flags->field_0x11c)
        flags->field_0x114 = false;

    RestoreFadeScreen();

    MuteSoundGroups(g_unk_7101d4d820, 1);
    fn_7100fdb9e0(MusicManager(), 1, true, -1.0f, 0.5f);
    fn_7100fd7b44(reinterpret_cast<UnkMusicMgr_b0019*>(MusicManager()), UnkMaskAll4(),
                  UnkMaskOf<UnkMusicMaskTag>::All(), 0.5f);
    fn_7100108b0c(g_unk_7101d4d820, 5, 0.0f);
    fn_710118a284(self);
}
