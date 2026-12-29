// CSPBTutoLogicAction unit (tools/tu_map.py, the name from reflection): the action's update. While enabled
// (+0x159), after the base step (fn_7100a55ac8) and with the game manager's tutorial composition
// (+0x2270, its +0x10): when the tutorial runs (+0x11), it follows the player's grab (the +0x1a0 object
// of +0x1b0, a CEmmyGrabSamusAttack: state 4 closes the tutorial once, states 13 and 7 reopen it),
// shows "#CAVE_CENTRALUNIT_TUTO_CAMERA" the first time, and once input 0x200 (input holder
// g_unk_7101d47340) is pressed with the autofocus aim camera active, closes it, shows
// "#CAVE_CENTRALUNIT_TUTO_HEATING" and logs "#MLOG_TUTO_OMEGA_STREAM" (kind 2) to the game manager's
// +0x2128. Then, with +0x190 set, runs the inner action at +0xa0 (fn_7100a5377c).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkAtExit.h"
#include "base/UnkDestructors.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CChozoCommanderAIComponent.h"
#include "game/CEmmyOverrideDeathPositionDef.h"
#include "game/CTriggerLogicAction.h"
#include "game/GUI/CTutorialComposition.h"
#include "game/UnkAttackComponent.h"
#include "game/UnkCameraCtrl.h"
#include "game/UnkGameManager.h"
#include "game/UnkSPRTutoLogicAction.h"
#include "game/UnkTU0.h"
#include "game/nn/time.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::global::CStrId;

struct UnkTutoExitAction_b47;

struct UnkTutorialComposition;
struct UnkTutorialRequest;

struct UnkGrabAttack_b55 {
    const base::reflection::CType* GetType() {
        return (*reinterpret_cast<const base::reflection::CType* (***)(UnkGrabAttack_b55*)>(this))[0](this);
    }
};
s32 fn_710050b910(UnkGrabAttack_b55* self);

struct UnkInputHolder;

struct UnkInput_b55 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual bool IsPressed(u32 button, u32 mask);
};

struct UnkSPBInner_b55;
void fn_7100a5377c(UnkSPBInner_b55* self, void* arg);

struct UnkMlogMessage_b42a1;

struct UnkMlogMessage_b55 {
    u32 kind;
    base::global::CStrId text;
    base::global::CRntVector<base::UnkStrIdMember> args;

    UnkMlogMessage_b55(u32 k, const CStrId& t) : kind(k), text(t), args(0xc) {}
    inline ~UnkMlogMessage_b55() { args.Free(); }
};

struct UnkSPBTutoAction_b55 {
    u8 pad_0x0[0x10];
    bool shown;     // 0x10
    bool running;   // 0x11
    bool closed;    // 0x12
    u8 pad_0x13;
    s32 step;       // 0x14
    u8 pad_0x18[0xa0 - 0x18];
    UnkSPRTutoLogicAction_b52 inner;  // 0xa0
    bool inner_on;           // 0x190
    u8 pad_0x191[0x1f];
    UnkAttackComponent* field_0x1b0;
};

static inline UnkInputHolder* InputHolder() {
    if (!g_unk_7101d47340) {
        auto* h = static_cast<UnkInputHolder*>(AllocateObject(0x48, 0x3f));
        fn_710006cd9c(h);
        g_unk_7101d47340 = h;
    }
    return g_unk_7101d47340;
}

void CSPBTutoLogicAction_UpdateCentralUnitTutoPrompts(char* self_, void* arg) {
    auto* self = reinterpret_cast<UnkSPBTutoAction_b55*>(self_);
    if (!self->inner.enabled)
        return;
    fn_7100a55ac8(reinterpret_cast<UnkTutoExitAction_b47*>(self));
    if (!g_unk_7101d47310->field_0x2270)
        return;
    auto* tuto = reinterpret_cast<UnkTutorialComposition*>(static_cast<WeakHandle*>(g_unk_7101d47310->field_0x2270)->target);
    if (!tuto)
        return;
    if (self->running) {
        if (self->field_0x1b0) {
            if (auto* grab = static_cast<UnkGrabAttack_b55*>(self->field_0x1b0->field_0x1a0)) {
                if (fn_710009d50c(grab->GetType(), fn_7100504d60())) {
                    s32 state = fn_710050b910(grab);
                    if (state == 4) {
                        if (!self->closed) {
                            self->closed = true;
                            fn_7100b8903c(tuto, nullptr);
                        }
                        return;
                    }
                    if (self->closed && (state == 13 || state == 7)) {
                        self->closed = false;
                        self->shown = false;
                        self->step = -1;
                    }
                }
            }
        }
        if (self->closed)
            return;
        if (self->step == -1 && !self->shown) {
            static CStrId s_camera("#CAVE_CENTRALUNIT_TUTO_CAMERA", true);
            fn_7100b88f10(tuto, &s_camera);
            g_unk_71726e1ee8 = 2;
            self->shown = true;
        }
        auto* input = *reinterpret_cast<UnkInput_b55**>(InputHolder());
        if (!input->IsPressed(0x200, 0xfd)) {
            self->step = -1;
        } else {
            auto* ctrl = fn_71010e2080(fn_7100defcec(g_unk_7101d47310));
            if (ctrl && fn_710009d50c(reinterpret_cast<UnkGrabAttack_b55*>(ctrl)->GetType(), fn_7100720464()) &&
                self->step == -1) {
                fn_7100b8903c(tuto, nullptr);
                static CStrId s_heating("#CAVE_CENTRALUNIT_TUTO_HEATING", true);
                fn_7100b88f10(tuto, &s_heating);
                UnkMlogMessage_b55 message(2, CStrId("#MLOG_TUTO_OMEGA_STREAM", true));
                fn_7100456b7c(g_unk_7101d47310->field_0x2128,
                              reinterpret_cast<const UnkMlogMessage_b42a1*>(&message));
                self->shown = false;
                self->step = 0;
            }
        }
    }
    if (self->inner_on)
        fn_7100a5377c(reinterpret_cast<UnkSPBInner_b55*>(&self->inner), arg);
}
