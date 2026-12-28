// Unit 1703: the title screen's first phase. While the video 0x48 plays (and is not yet in state
// 0xd), and the title is armed, any input press stops it, starts the screen fade and opens the main menu;
// otherwise it sets up the labels.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "base/global/CRntVector.h"
#include "game/UnkGameManager.h"
#include "game/UnkGuiDisplayObject.h"
#include "game/UnkTU0.h"
#include "game/UnkTU1703.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2578.h"
#include "game/UnkTU2656.h"
#include "game/UnkTitleScreenA.h"
#include "game/nn/time.h"
#include "types.h"

using base::global::CRntString;
using base::global::CStrId;

struct UnkMainMenu_ovb0186;
void fn_7101190700(UnkMainMenu_ovb0186* menu);

static inline UnkVideoManager* VideoManager() {
    UnkVideoManager* m = g_unk_7101d47320;
    if (!m) {
        m = static_cast<UnkVideoManager*>(AllocateObject(0x150, 0x3f));
        fn_7100ef3494(m);
        g_unk_7101d47320 = m;
    }
    return m;
}

static inline UnkInputHolder* InputHolder() {
    if (!g_unk_7101d47340) {
        auto* h = static_cast<UnkInputHolder*>(AllocateObject(0x48, 0x3f));
        fn_710006cd9c(h);
        g_unk_7101d47340 = h;
    }
    return g_unk_7101d47340;
}

struct UnkInput_lb53448 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual void vf_0x38();
    virtual bool IsPressed(u32 button, u32 mask);
};

struct UnkTitleLabel_lb53448 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual void vf_0x38();
    virtual void vf_0x40();
    virtual void vf_0x48();
    virtual void vf_0x50();
    virtual void vf_0x58();
    virtual void vf_0x60();
    virtual void vf_0x68();
    virtual void vf_0x70();
    virtual void SetState(s32 id, s32 value);
};

struct UnkTitleScreenAFull_lb53448 : UnkTitleScreenA {
    bool armed;  // 0x40
};

static inline UnkTitleLabel_lb53448* FindLabel(UnkGuiDisplayObject* root, const char* name) {
    return reinterpret_cast<UnkTitleLabel_lb53448*>(fn_71011d94d4(static_cast<UnkGuiDisplayObjectContainer*>(root), CStrId(name, true)));
}

// NON_MATCHING(minor): instruction order only: four instructions are scheduled differently
void fn_7100b53448(UnkTitleScreenA* screen) {
    auto* self = static_cast<UnkTitleScreenAFull_lb53448*>(screen);
    if (!(fn_7100f00778(VideoManager()) && fn_7100f0220c(VideoManager(), 0x48)) &&
        fn_7100f00778(VideoManager()) && fn_7100f00a24(VideoManager(), 0x48)) {
        if (!self->armed)
            return;
        auto* input = *reinterpret_cast<UnkInput_lb53448**>(InputHolder());
        if (input->IsPressed(1, 0xfd) || input->IsPressed(0x400, 0xfd) || input->IsPressed(0x800, 0xfd) ||
            input->IsPressed(2, 0xfd) || input->IsPressed(8, 0xfd) || input->IsPressed(4, 0xfd)) {
            fn_7100f011c4(VideoManager(), 0x48);
            UnkGameManager* manager = g_unk_7101d47310;
            base::math::Vector3 b(0.0f, 0.0f, 0.0f);
            {
                base::math::Vector3 a(0.0f, 0.0f, 0.0f);
                fn_7101053968(&manager->field_0x1040, &a, &b, 0.5f, 1.0f, 0.0f);
            }
            void* menu = fn_7100deab70(g_unk_7101d47310, CRntString("MAINMENU"));
            if (menu)
                fn_7101190700(reinterpret_cast<UnkMainMenu_ovb0186*>(menu));
        }
        return;
    }
    fn_7100b53fa0(self);
    UnkTitleLabel_lb53448* press = FindLabel(self->root, "PressALabel");
    UnkTitleLabel_lb53448* version = FindLabel(self->root, "VersionLabel");
    UnkTitleLabel_lb53448* nintendo = FindLabel(self->root, "NintendoLabel");
    if (press) {
        fn_71011cdce8(reinterpret_cast<UnkGuiDisplayObject*>(press), true);
        self->field_0x28 = 1.0f;
        press->SetState(-0x8c, 0);
    }
    if (version)
        version->SetState(-0x8c, 0);
    if (nintendo) {
        fn_71011cdce8(reinterpret_cast<UnkGuiDisplayObject*>(nintendo), true);
        nintendo->SetState(-0x8c, 0);
    }
}
