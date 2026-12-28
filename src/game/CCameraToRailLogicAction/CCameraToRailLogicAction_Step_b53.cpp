// CCameraToRailLogicAction unit (tools/tu_map.py, the name from reflection): the action's step. After the
// base step (fn_7100a55ac8), with the flag at +0x10 set it points the rail camera controller (when the
// holder's controller for the id at +0x1d30 of the id table is a CRailCameraCtrl) at the +0x30 part of the
// rail component of the entity at +8, then switches to that id; with the flag clear it runs
// fn_7100a4dffc on the holder and switches to the id at +0x17e0.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflStatics.h"
#include "game/CCameraComponent.h"
#include "game/CTriggerLogicAction.h"
#include "game/UnkGameManager.h"
#include "game/UnkGameManagerIdTable.h"
#include "reflected/CCameraRailComponent.h"
#include "types.h"

using base::global::CStrId;

struct UnkTutoExitAction_b47;

struct UnkRailCameraCtrl_b53 {
    void** vtable;
    u8 pad_0x8[0x2a0 - 0x8];
    void* field_0x2a0;

    const void* vf_0x0() { return reinterpret_cast<const void* (*)(UnkRailCameraCtrl_b53*)>(vtable[0])(this); }
};
struct UnkCameraCtrl;

struct UnkRefl_fn_7100a4df20;
template <>
base::reflection::ReflectedObject*
base::reflection::refl_FindTyped<UnkRefl_fn_7100a4df20>(void*);

void fn_7100a4dffc(CCameraComponent* holder);

struct UnkCameraToRailAction_b53 {
    void* vtable;
    void* entity;  // 0x8
    bool enable;   // 0x10
};

void CCameraToRailLogicAction_SwitchCameraToOrFromRail(UnkCameraToRailAction_b53* self) {
    fn_7100a55ac8(reinterpret_cast<UnkTutoExitAction_b47*>(self));
    bool enable = self->enable;
    CCameraComponent* holder = fn_7100defcec(g_unk_7101d47310);
    if (enable) {
        if (!holder)
            return;
        auto* ctrl = reinterpret_cast<UnkRailCameraCtrl_b53*>(fn_71010e389c(holder, &GameManagerIdTable().field_0x1d30));
        if (ctrl && ctrl->vf_0x0() == fn_71009d6164()) {
            auto* rail = reinterpret_cast<CCameraRailComponent*>(
                base::reflection::refl_FindTyped<UnkRefl_fn_7100a4df20>(self->entity));
            if (rail)
                ctrl->field_0x2a0 = &rail->oCameraRail;
        }
        fn_71010e4168(holder, &GameManagerIdTable().field_0x1d30, false);
    } else {
        if (!holder)
            return;
        fn_7100a4dffc(holder);
        fn_71010e4168(holder, &GameManagerIdTable().field_0x17e0, false);
    }
}
