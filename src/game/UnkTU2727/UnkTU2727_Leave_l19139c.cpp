// Unit 2727 (gui/scripts/msemenu_mainmenu.lua): the main menu leaves for a screen. Resets the render
// parameters, drops its two GUI objects (credits) or hides its panel, fades its sound out and stops the title
// video, and hands over to the game manager.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/snd/UnkSound.h"
#include "base/snd/UnkSoundMgr.h"
#include "game/UnkGameManager.h"
#include "game/UnkGuiDisplayObject.h"
#include "game/UnkGuiRoot.h"
#include "game/UnkRenderManager.h"
#include "game/UnkTU0.h"
#include "game/UnkTU101.h"
#include "game/UnkTU23.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2578.h"
#include "game/UnkTU315.h"
#include "game/UnkTU99.h"
#include "base/snd/SoundHandle.h"
#include "base/snd/SoundSlot.h"
#include "base/global/StringPoolInternals.h"
#include "types.h"

void fn_7100108ad4(UnkSoundMgr* self, u32 kind, bool flag, f32 time);

struct UnkMenuWidget_l19139c {
    virtual void vf_0x0(); virtual void vf_0x8(); virtual void vf_0x10(); virtual void vf_0x18();
    virtual void vf_0x20(); virtual void vf_0x28(); virtual void vf_0x30(); virtual void vf_0x38();
    virtual void vf_0x40(); virtual void vf_0x48(); virtual void vf_0x50(); virtual void vf_0x58();
    virtual void vf_0x60(); virtual void vf_0x68(); virtual void vf_0x70(); virtual void vf_0x78();
    virtual void vf_0x80(); virtual void vf_0x88(); virtual void vf_0x90(); virtual void vf_0x98();
    virtual void vf_0xa0(); virtual void vf_0xa8(); virtual void vf_0xb0(); virtual void vf_0xb8();
    virtual void vf_0xc0(); virtual void vf_0xc8(); virtual void vf_0xd0(); virtual void vf_0xd8();
    virtual void vf_0xe0(); virtual void vf_0xe8(); virtual void vf_0xf0(); virtual void vf_0xf8();
    virtual void vf_0x100(); virtual void vf_0x108(); virtual void vf_0x110(); virtual void vf_0x118();
    virtual void vf_0x120(); virtual void vf_0x128(); virtual void vf_0x130(); virtual void vf_0x138();
    virtual void vf_0x140(); virtual void vf_0x148(); virtual void vf_0x150(); virtual void vf_0x158();
    virtual void vf_0x160(); virtual void vf_0x168(); virtual void vf_0x170(); virtual void vf_0x178();
    virtual void vf_0x180(); virtual void vf_0x188(); virtual void vf_0x190(); virtual void vf_0x198();
    virtual void vf_0x1a0(); virtual void vf_0x1a8(); virtual void vf_0x1b0(); virtual void vf_0x1b8();
    virtual void vf_0x1c0(); virtual void vf_0x1c8(); virtual void vf_0x1d0(); virtual void vf_0x1d8();
    virtual void vf_0x1e0(); virtual void vf_0x1e8(); virtual void vf_0x1f0(); virtual void vf_0x1f8();
    virtual void vf_0x200(); virtual void vf_0x208(); virtual void vf_0x210(); virtual void vf_0x218();
    virtual void vf_0x220(); virtual void vf_0x228(); virtual void vf_0x230(); virtual void vf_0x238();
    virtual void vf_0x240();
    virtual void vf_0x248();  // takes the widget off the screen
};

struct UnkMenuWidgetHolder_l19139c {
    u8 pad_0x0[0x10];
    UnkMenuWidget_l19139c* widget;  // 0x10
};

struct UnkMainMenu_l19139c {
    u8 pad_0x0[0x48];
    void (*onLeave)();                         // 0x48
    UnkGuiDisplayObject* panel;                // 0x50
    u8 pad_0x58[0x10];
    UnkMenuWidgetHolder_l19139c* credits[2];   // 0x68
    u8 pad_0x78[0x3c8];
    base::snd::SoundHandle sound;              // 0x440
};

struct UnkVideoManager_l19139c {
    u8 pad_0x0[0x11c];
    f32 brightness;  // 0x11c
};

struct UnkGameManagerView_l19139c {
    u8 pad_0x0[0x600];
    s32 state;  // 0x600
};

static inline UnkMenuWidget_l19139c* Widget(UnkMenuWidgetHolder_l19139c* holder) {
    return holder ? holder->widget : nullptr;
}

static inline void DropWidget(UnkMenuWidgetHolder_l19139c* const& holder) {
    if (UnkMenuWidget_l19139c* widget = Widget(holder)) {
        widget->vf_0x248();
        fn_71011b57c4(g_unk_717271e8f8, Widget(holder));
    }
}

// Tells the playing sound to stop and forgets it.
static inline void FadeOut(base::snd::SoundHandle* handle) {
    base::snd::SoundSlot* ref = handle->ref;
    if (ref && ref->serial == handle->serial && handle->serial != -1 && ref->object) {
        fn_7100105a80(ref->object, 0.0f, 0.0f);
        *handle = g_unk_7108b6c460;
    }
}

static inline UnkVideoManager* VideoManager() {
    UnkVideoManager* m = g_unk_7101d47320;
    if (!m) {
        m = static_cast<UnkVideoManager*>(AllocateObject(0x150, 0x3f));
        fn_7100ef3494(m);
        g_unk_7101d47320 = m;
    }
    return m;
}

void fn_710119139c(UnkMainMenu_l19139c* self, char* screen) {
    f32 value = 1.0f;
    fn_7100219294(g_unk_7101d47300, 0x098464e77967a19eULL, &value, 2);
    fn_7100219294(g_unk_7101d47300, 0x9c4f904016c7fa77ULL, &value, 2);
    value = 0.0f;
    fn_7100219294(g_unk_7101d47300, 0x9425d28bc42d531cULL, &value, 2);
    fn_7100219d4c(g_unk_7101d47300, true, 0);
    fn_7100219cb0(g_unk_7101d47300, true, 0);
    fn_7100219da4(g_unk_7101d47300, false, true, 2);

    if (StringBuffer_Differs(screen, "CREDITS")) {
        DropWidget(self->credits[0]);
        DropWidget(self->credits[1]);
        fn_7100000790("msemessage.SetTextVersionEnabled", "b", false);
        FadeOut(&self->sound);
        fn_7100f011c4(VideoManager(), 0x4a);
        fn_7100f00714(VideoManager());
        reinterpret_cast<UnkVideoManager_l19139c*>(VideoManager())->brightness = 1.0f;
    } else {
        fn_71011cf2a4(self->panel, false);
        fn_71011cdce8(self->panel, false);
    }

    fn_7100108ad4(g_unk_7101d4d820, 5, false, 0.2f);
    fn_71000fbe1c(reinterpret_cast<UnkRampTable*>(&g_unk_7101d4d820->field_0x8), 5, 0.0f, 0.3f);
    UnkGameManager* manager = g_unk_7101d47310;
    reinterpret_cast<UnkGameManagerView_l19139c*>(manager)->state = 3;
    fn_7100e01164(manager, false);
    if (self->onLeave)
        self->onLeave();
}
