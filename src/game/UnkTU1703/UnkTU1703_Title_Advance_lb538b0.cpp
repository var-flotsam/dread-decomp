// Unit 1703 (title screen of src/game/UnkUnit1703/UnkUnit1703_TitleLabels_b49.cpp): once the video 0x49
// plays, the pad's button 1 is pressed and the target has changed its word, a screen whose delay has run
// below zero shows its "PressALabel" (when it is a visible one), plays the GUI's sound, flashes the effect
// player and goes on to state 3.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "game/GUI/CAmiiboComposition.h"
#include "game/StepTitleScreenPhasesByState.h"
#include "game/UnkGameManager.h"
#include "game/UnkGuiDisplayObject.h"
#include "game/UnkGuiRoot.h"
#include "game/UnkInputHolder.h"
#include "game/UnkTU0.h"
#include "game/UnkTU1703.h"
#include "game/UnkTU2578.h"
#include "game/UnkTU2656.h"
#include "game/UnkTU2747.h"
#include "game/UnkVec_710048a194.h"
#include "game/nn/time.h"
#include "game/sound/SGUISoundEventsSelector.h"
#include "types.h"

using base::global::CStrId;

struct UnkVideoManager;
struct UnkTitleScreenA;

static inline UnkVideoManager* VideoManager() {
    UnkVideoManager* m = g_unk_7101d47320;
    if (!m) {
        m = static_cast<UnkVideoManager*>(AllocateObject(0x150, 0x3f));
        fn_7100ef3494(m);
        g_unk_7101d47320 = m;
    }
    return m;
}

struct UnkPadInputView_lb538b0 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual void vf_0x38();
    virtual bool IsPressed(u32 button, u32 id);
};

struct UnkTitleTarget {
    u8 pad_0x0[0x280];
    s32 field_0x280;
};

struct UnkTitleScreenWait_lb538b0 {
    void* vtable;
    UnkGuiDisplayObjectContainer* root;  // 0x8
    s32 state;                  // 0x10
    s32 field_0x14;
    f32 delay;  // 0x18
    u8 pad_0x1c[0xc];
    f32 field_0x28;
};

void fn_7100b538b0(UnkTitleScreenA* screen, UnkTitleTarget* target) {
    UnkTitleScreenWait_lb538b0* self = reinterpret_cast<UnkTitleScreenWait_lb538b0*>(screen);
    if (!fn_7100f00778(VideoManager()))
        return;
    if (!fn_7100f00a24(VideoManager(), 0x49))
        return;
    if (!g_unk_7101d47340) {
        UnkInputHolder* holder = static_cast<UnkInputHolder*>(AllocateObject(0x48, 0x3f));
        fn_710006cd9c(holder);
        g_unk_7101d47340 = holder;
    }
    UnkInputHolder* holder = g_unk_7101d47340;
    if (target->field_0x280 == self->field_0x14)
        return;
    if (!reinterpret_cast<UnkPadInputView_lb538b0*>(holder->input)->IsPressed(1, 0xfd))
        return;
    if (!(self->delay < 0.0f))
        return;
    UnkGuiDisplayObject* press = fn_71011d94d4(self->root, CStrId("PressALabel", true));
    if (fn_71011ceb34(press)) {
        self->field_0x28 = -1.0f;
        reinterpret_cast<void (*)(UnkGuiDisplayObject*, s32)>((*reinterpret_cast<void***>(press))[0x1e0 / 8])(press, 1);
    }
    self->delay = 0.5f;
    fn_7100fc9d78(g_unk_717275c380, &g_unk_71729f0180, self->root);
    if (fn_7100f00778(VideoManager())) {
        void* fx = g_unk_7101d47310->field_0x1040;
        base::math::CVector3D v;
        v.x = 1.0f;
        v.y = 1.0f;
        v.z = 1.0f;
        fn_7101053850(fx, reinterpret_cast<UnkVec_710048a194*>(&v), 1, 0.5f, 1.0f);
        v.x = 1.0f;
        v.y = 1.0f;
        v.z = 1.0f;
        fn_7101053c14(fx, 0.5f, 0.5f, &v, 1.0f);
    }
    fn_710002ffb4(&g_unk_717271e8f8->field_0xca8, &g_unk_7172764740);
    self->state = 3;
}
