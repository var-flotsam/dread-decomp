// Unit 2726 (gui/scripts/msemenu_ingame.lua): the in-game menu's tick: opens the main menu when asked, updates the
// managers unless paused, makes the menu's items again when the language changes and fades its pictures in.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntString.h"
#include "base/global/CRntVector.h"
#include "engine/scene/UnkToggle.h"
#include "game/CAbilityEnergyWave.h"
#include "game/CDizzeanSwarmControllerComponent.h"
#include "game/CTeamManager/CTunableTeamManager.h"
#include "game/UnkBufferStringPool.h"
#include "game/UnkGameManager.h"
#include "game/UnkGuiDisplayObject.h"
#include "game/UnkGuiRoot.h"
#include "game/UnkNavMeshManager.h"
#include "game/UnkRenderManager.h"
#include "game/UnkTU0.h"
#include "game/UnkTU223.h"
#include "game/UnkTU2538.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2560.h"
#include "game/UnkTU2578.h"
#include "game/UnkTU2656.h"
#include "game/UnkTU2726.h"
#include "game/UnkTU2730.h"
#include "game/UnkTU2733.h"
#include "game/UnkTU2737.h"
#include "game/UnkTU2744.h"
#include "game/UnkTU2747.h"
#include "types.h"

using base::global::CRntString;

struct UnkFrameTimer;
struct UnkIngameMenu_l18977c;
struct UnkShotManager;

void fn_7101186a80();                                     // makes the menu's two items
void fn_7101188a08(UnkIngameMenu_l18977c* self);          // refreshes the menu
f32 fn_7100081020(UnkFrameTimer* timer);                  // the frame's time
void fn_7100e047f4(UnkGameManager* self, f32 a, f32 b);
void fn_7100e04814(UnkGameManager* self, f32 a, f32 b);
void fn_7100e04834(UnkGameManager* self, f32 a, f32 b);
void fn_7100ebf678(UnkNavMeshManager* self, f32 dt);
void fn_71011a768c(char* self, f32 dt);
void fn_7101197e2c(void* gui, f32 value);
void fn_7100dec1d8(UnkGameManager* self, f32 value, bool flag);
void fn_7100ed6c08(UnkShotManager* self, f32 dt);
void fn_7100dacd00(UnkEmmyRegistry_b55* self, f32 dt);
void fn_7100e1bf68(void* self, f32 dt);

// The menu's two labels and its two render items.
struct UnkMenuWidgets_l189e6c {
    UnkGuiDisplayObject* labels[2];
    UnkMenuItem_l187f44* items[2];
};
__attribute__((visibility("hidden"))) extern UnkMenuWidgets_l189e6c g_unk_7172a0b8e0;
// The language the items were made for.
__attribute__((visibility("hidden"))) extern s32 g_unk_7101cb51b0;

struct UnkVideoManager_l188404 {
    u8 pad_0x0[0x11c];
    f32 brightness;
};

struct UnkPlayer_l188404 {
    u8 pad_0x0[0x2e0];
    s32 field_0x2e0;
};

struct UnkPlayerRef_l188404 {
    u8 pad_0x0[0x10];
    UnkPlayer_l188404* target;
};

// The in-game menu.
struct UnkIngameMenu_l188404 {
    u8 pad_0x0[0x50];
    bool field_0x50;
    u8 pad_0x51[0x9f];
    UnkPlayerRef_l188404* player;  // 0xf0
    u8 pad_0xf8[0x168];
    s32 field_0x260;
    u8 pad_0x264[0x54];
    f32 time_left;    // 0x2b8, of the fade; negative when there is none
    bool field_0x2bc;  // the main menu is to open
};
static_assert(__builtin_offsetof(UnkIngameMenu_l188404, player) == 0xf0, "layout");
static_assert(__builtin_offsetof(UnkIngameMenu_l188404, field_0x2bc) == 0x2bc, "layout");

// The place a display object is given in the drawing order.
struct UnkSortView_l188404 {
    u8 pad_0x0[0x13c];
    s32 sort_key;  // 0x13c
    u8 pad_0x140[0x46];
    bool sort_key_changed;  // 0x186
};
static_assert(__builtin_offsetof(UnkSortView_l188404, sort_key_changed) == 0x186, "layout");

static inline UnkVideoManager* VideoManager() {
    if (!g_unk_7101d47320) {
        auto* manager = static_cast<UnkVideoManager*>(AllocateObject(0x150, 0x3f));
        fn_7100ef3494(manager);
        g_unk_7101d47320 = manager;
    }
    return g_unk_7101d47320;
}

static inline UnkObj_71011a50cc* Scheduler_l188404() {
    if (!g_unk_71727bc260) {
        auto* object = static_cast<UnkObj_71011a50cc*>(AllocateObject(0x98, 0x3f));
        fn_71011a50cc(object);
        g_unk_71727bc260 = object;
    }
    return g_unk_71727bc260;
}

static inline UnkNavMeshManager* NavMeshManager_l188404() {
    if (!g_unk_71726a4510) {
        auto* manager = static_cast<UnkNavMeshManager*>(AllocateObject(0x62ec8, 0x3f));
        fn_7100ebf278(manager);
        g_unk_71726a4510 = manager;
    }
    return g_unk_71726a4510;
}

static inline char* TeamManager_l188404() {
    if (!g_unk_71726b2398) {
        char* instance = static_cast<char*>(AllocateObject(0x108, 0x3f));
        fn_71011a664c(instance);
        g_unk_71726b2398 = instance;
    }
    return g_unk_71726b2398;
}

static inline void* BillboardManager_l188404() {
    if (!g_unk_71726da048) {
        void* manager = AllocateObject(0xe0, 0x3f);
        fn_7100e1bca4(manager);
        g_unk_71726da048 = manager;
    }
    return g_unk_71726da048;
}

static inline UnkLanguage* Language_l188404() {
    if (!g_unk_7101d47358) {
        auto* language = static_cast<UnkLanguage*>(AllocateObject(0x2068, 0x3f));
        fn_710119c020(language);
        g_unk_7101d47358 = language;
    }
    return g_unk_7101d47358;
}

static inline f32 FrameTime_l188404() {
    return fn_7100081020(reinterpret_cast<UnkFrameTimer*>(g_unk_7101d47328));
}

static inline void SetVideoBrightness_l188404(f32 level) {
    reinterpret_cast<UnkVideoManager_l188404*>(VideoManager())->brightness = level;
}

static inline void SetSortKey_l188404(UnkGuiDisplayObject* object, s32 key) {
    UnkSortView_l188404* view = reinterpret_cast<UnkSortView_l188404*>(object);
    view->sort_key = key;
    view->sort_key_changed = true;
}

static inline void SetItemAlpha_l188404(const UnkMenuItem_l187f44* item, f32 alpha) {
    UnkCamera_l1898b4* camera = item->holder->camera;
    fn_710019c564(camera, camera->x, camera->y, camera->z, alpha);
}

static inline f32 Clamp01_l188404(f32 v) {
    return !(v <= 0.0f) ? (!(v >= 1.0f) ? v : 1.0f) : 0.0f;
}

// Hides the menu's pictures and stops the game-over videos.
static inline void HidePictures_l188404(UnkIngameMenu_l188404* self) {
    fn_710020ac34(&g_unk_7172a0b8e0.items[0]->toggle, false);
    fn_710020ac34(&g_unk_7172a0b8e0.items[1]->toggle, false);
    fn_71011cdce8(g_unk_7172a0b8e0.labels[0], false);
    fn_71011cdc30(g_unk_7172a0b8e0.labels[0], false);
    fn_71011cdce8(g_unk_7172a0b8e0.labels[1], false);
    fn_71011cdc30(g_unk_7172a0b8e0.labels[1], false);

    fn_7100f011c4(VideoManager(), 0x4c);
    fn_7100f011c4(VideoManager(), 0x4d);
    SetVideoBrightness_l188404(1.0f);
    fn_7100f00714(VideoManager());

    self->time_left = -1.0f;
}

void fn_7101188404(UnkIngameMenu_l188404* self, f32 dt) {
    if (self->field_0x2bc && !fn_7101053a98(g_unk_7101d47310->field_0x1040)) {
        fn_7100deac9c(g_unk_7101d47310, CRntString("MAINMENU"));
        self->field_0x2bc = false;
        if (fn_7100f00a24(VideoManager(), 0x4c) || fn_7100f00a24(VideoManager(), 0x4d))
            HidePictures_l188404(self);
    }

    fn_7101188a08(reinterpret_cast<UnkIngameMenu_l18977c*>(self));
    fn_71011a5798(Scheduler_l188404(), self->field_0x50 || fn_71011b3838(g_unk_717271e8f8), dt);

    if (self->player && self->player->target) {
        if (self->player->target->field_0x2e0 == 1) {
            fn_7100e047f4(g_unk_7101d47310, FrameTime_l188404(), 1.0f);
            fn_7100e04814(g_unk_7101d47310, FrameTime_l188404(), 1.0f);
        }
        fn_7100e04834(g_unk_7101d47310, FrameTime_l188404(), 1.0f);
    }

    fn_7100ebf678(NavMeshManager_l188404(), dt);
    if (!self->field_0x50 && !fn_71011b3838(g_unk_717271e8f8) && self->field_0x260 <= 1) {
        fn_71011a768c(TeamManager_l188404(), dt);
        if (fn_7101196fd8(g_unk_7101d47330))
            fn_7101197e2c(g_unk_7101d47330, dt);
        if (!fn_7101196fd8(g_unk_7101d47330))
            fn_7100dec1d8(g_unk_7101d47310, dt, true);
        fn_7100ed6c08(static_cast<UnkShotManager*>(g_unk_71726af0b0), dt);
        fn_7100dacd00(g_unk_71726af0a8, dt);
        fn_7100e1bf68(BillboardManager_l188404(), dt);
    }

    if (g_unk_7101cb51b0 != fn_710119c9f4(Language_l188404())) {
        // The items are made again, each shown or hidden as it was (the flags are bytes that are only 0 or 1).
        bool first_shown = *reinterpret_cast<bool*>(&g_unk_7172a0b8f0[0]->toggle.flag_0xf9);
        bool second_shown = *reinterpret_cast<bool*>(&g_unk_7172a0b8f0[1]->toggle.flag_0xf9);
        fn_71002199d8(g_unk_7101d47300, g_unk_7172a0b8f0[0], 2);
        g_unk_7172a0b8f0[0] = nullptr;
        fn_71002199d8(g_unk_7101d47300, g_unk_7172a0b8f0[1], 2);
        g_unk_7172a0b8f0[1] = nullptr;
        fn_7101186a80();
        fn_710020ac34(&g_unk_7172a0b8f0[0]->toggle, first_shown);
        fn_710020ac34(&g_unk_7172a0b8f0[1]->toggle, second_shown);
    }

    if (self->time_left >= 0.0f) {
        const f32 alpha = self->time_left / -1.5f + 1.0f;
        SetVideoBrightness_l188404(fn_7100f00a24(VideoManager(), 0x4d) ? alpha * 0.9f : alpha);
        self->time_left = Clamp01_l188404(self->time_left - dt);
        SetSortKey_l188404(g_unk_7172a0b8e0.labels[0], -2004);
        SetSortKey_l188404(g_unk_7172a0b8e0.labels[1], -2004);
        fn_71011cfba8(g_unk_7172a0b8e0.labels[0], alpha);
        fn_71011cfba8(g_unk_7172a0b8e0.labels[1], alpha);
        SetItemAlpha_l188404(g_unk_7172a0b8e0.items[0], alpha);
        SetItemAlpha_l188404(g_unk_7172a0b8e0.items[1], alpha);
    }
}
