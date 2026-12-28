// Unit 2727 (gui/scripts/msemenu_mainmenu.lua): the main menu opens for a screen. Resets the render
// parameters, hides the loading screen, sets the menu up (or only shows its panel, for the credits), starts
// the main theme and, for a named screen, the title video 0x4a.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "base/math/UnkZeroVector3.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CBossAIComponent.h"
#include "game/GUI/CMainMenu.h"
#include "game/UnkGameManager.h"
#include "game/UnkGuiDisplayObject.h"
#include "game/UnkGuiRoot.h"
#include "game/UnkMask.h"
#include "game/UnkMusicMode.h"
#include "game/UnkObj_71011a50cc.h"
#include "game/UnkRenderManager.h"
#include "game/UnkTU0.h"
#include "game/UnkTU23.h"
#include "game/UnkTU2538.h"
#include "game/UnkTU2544.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2557.h"
#include "game/UnkTU2578.h"
#include "game/UnkTU2656.h"
#include "game/UnkTU2725.h"
#include "game/UnkTU2727.h"
#include "game/UnkTU2737.h"
#include "game/UnkTU2744.h"
#include "game/UnkTU315.h"
#include "game/nn/time.h"
#include "game/sound/CMusicManager.h"
#include "game/sound/CMusicManager/CTunableMusicManager.h"
#include "types.h"

using base::global::CRntString;
using base::global::CStrId;

struct UnkGameManagerProfile;
struct UnkMainMenu_ovb0186;
void fn_7100108ad4(UnkSoundMgr* self, u32 kind, bool flag, f32 time);
void fn_7100df8128(UnkGameManagerProfile* self);
void fn_7100e13738(UnkLoadingScreen* self);
bool fn_7101190fa4(UnkMainMenu_ovb0186* self, void* arg);

extern CStrId g_unk_7172a0b9c8 __attribute__((visibility("hidden")));
extern CRntString g_unk_7172a0b9d0 __attribute__((visibility("hidden")));

struct UnkMainMenu_l1909e4 {
    u8 pad_0x0[0x50];
    base::reflection::ReflectedObject* panel;  // 0x50
    u8 pad_0x58[0x8];
    s32 slot;  // 0x60: the save slot the panel opens on, or -1
    u8 pad_0x64[0x438 - 0x64];
    bool ready;  // 0x438
};

struct UnkVideoManager_l19139c {
    u8 pad_0x0[0x11c];
    f32 brightness;  // 0x11c
};

static inline bool IsEmpty(const CRntString* text) {
    return text->data ? *text->data == '\0' : true;
}

// The loading screen, created on first use.
static inline UnkLoadingScreen* LoadingScreen() {
    UnkLoadingScreen* screen = g_unk_7101d47380;
    if (!screen) {
        screen = static_cast<UnkLoadingScreen*>(AllocateObject(0x220, 0x3f));
        fn_7100e0f89c(screen);
        g_unk_7101d47380 = screen;
    }
    return screen;
}

// The music manager, created on first use.
static inline void* MusicManager() {
    void* manager = g_unk_71726bc560;
    if (!manager) {
        manager = AllocateObject(0xf18, 0x3f);
        fn_7100fd3804(manager);
        g_unk_71726bc560 = static_cast<UnkMgr_0xf18*>(manager);
    }
    return manager;
}

// A music mode passed by value.
struct UnkMusicKind_l1909e4 {
    u32 kind;
    UnkMusicKind_l1909e4(u32 value) : kind(value) {}
    UnkMusicKind_l1909e4(const UnkMusicKind_l1909e4& other) : kind(other.kind) {}
};

static inline void PlayTheme(void* music, const CRntString* name, UnkMusicKind_l1909e4 kind, f32 time) {
    fn_7100fd90d8(time, time, music, name, 7, reinterpret_cast<const UnkMusicMode*>(&kind), 0, 0, nullptr);
}

// The video manager, created on first use.
static inline UnkVideoManager* VideoManager() {
    UnkVideoManager* manager = g_unk_7101d47320;
    if (!manager) {
        manager = static_cast<UnkVideoManager*>(AllocateObject(0x150, 0x3f));
        fn_7100ef3494(manager);
        g_unk_7101d47320 = manager;
    }
    return manager;
}

void fn_71011909e4(UnkMainMenu_l1909e4* self, CRntString* screen) {
    bool empty = IsEmpty(screen);
    fn_7100218a1c(g_unk_7101d47300, true);
    f32 value = 1.0f;
    fn_7100219294(g_unk_7101d47300, 0x1bfe5fabd24ae2a0ULL, &value, 2);
    value = 0.0f;
    fn_7100219294(g_unk_7101d47300, 0x098464e77967a19eULL, &value, 2);
    fn_7100219294(g_unk_7101d47300, 0x9c4f904016c7fa77ULL, &value, 2);
    fn_7100219294(g_unk_7101d47300, 0x9425d28bc42d531cULL, &value, 2);
    fn_7100219d4c(g_unk_7101d47300, false, 0);
    fn_7100219cb0(g_unk_7101d47300, false, 0);
    fn_7100219da4(g_unk_7101d47300, true, true, 2);

    fn_7100e10d78(LoadingScreen(), 0);
    fn_7100e13738(LoadingScreen());
    fn_7100108ad4(g_unk_7101d4d820, 5, true, 0.2f);
    fn_7100000790("loadingscreen.HideMainMenuLoadingScreen", g_empty_text);
    reinterpret_cast<void (*)(char*, void*)>(fn_71011867ec)(reinterpret_cast<char*>(self), screen);
    if (!g_unk_7101d47340) {
        UnkInputHolder* holder = static_cast<UnkInputHolder*>(AllocateObject(0x48, 0x3f));
        fn_710006cd9c(holder);
        g_unk_7101d47340 = holder;
    }
    {
        CStrId menu("Menu", true);
    }
    if (!g_unk_71727bc260)
        g_unk_71727bc260 = new (AllocateObject(0x98, 0x3f)) UnkObj_71011a50cc();
    fn_7101053968(&g_unk_7101d47310->field_0x1040,
                  reinterpret_cast<base::math::Vector3*>(const_cast<base::math::CVector3D*>(&g_unk_710164779c)),
                  reinterpret_cast<base::math::Vector3*>(const_cast<base::math::CVector3D*>(&g_unk_710164779c)), 1.0f,
                  1.0f, 0.0f);
    fn_71011b3768(g_unk_717271e8f8);
    if (empty)
        fn_7100df8128(reinterpret_cast<UnkGameManagerProfile*>(g_unk_7101d47310));
    fn_7100df9728(g_unk_7101d47310);
    fn_7100df5e50(g_unk_7101d47310, "MainCamera");

    if (!self->ready || !empty) {
        if (CRntString_EqualsCString(screen, "CREDITS")) {
            fn_71011cf2a4(reinterpret_cast<UnkGuiDisplayObject*>(self->panel), true);
            fn_71011cdce8(reinterpret_cast<UnkGuiDisplayObject*>(self->panel), true);
        } else {
            self->ready = fn_7101190fa4(reinterpret_cast<UnkMainMenu_ovb0186*>(self), screen);
        }
    }

    void* music = MusicManager();
    fn_7100fd7b44(static_cast<UnkMusicMgr_b0019*>(music), UnkMask(4), UnkMaskOf<UnkMusicMaskTag>::All(), 0.0f);
    fn_7100fdd250(static_cast<UnkMgr_0xf18*>(music), 0, 0.0f);
    PlayTheme(music, &g_unk_7172a0b9d0, 0x4e, 0.1f);

    if (self->slot != -1) {
        base::reflection::ReflectedObject* panel = self->panel;
        if (panel && fn_710009d50c(panel->refl_GetDynamicClass(), fn_7100b34230()))
            fn_7100b35704(panel, self->slot, true);
        self->slot = -1;
    }
    if (!empty && fn_7100f00778(VideoManager())) {
        fn_7101191198(reinterpret_cast<UnkMenuSoundOwner_l191198*>(self), 0.0f);
        fn_7100f01838(VideoManager(), 0x4a);
        fn_7100f003e8(VideoManager(), 0x32);
        reinterpret_cast<UnkVideoManager_l19139c*>(VideoManager())->brightness = 0.75f;
    }
    fn_7100dcc2cc(reinterpret_cast<UnkRush_b0195*>(g_unk_71726bc570));
    fn_710002ffb4(&g_unk_717271e8f8->field_0xca8, &g_unk_7172a0b9c8);
}
