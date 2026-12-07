// Unit 2726 (gui/scripts/msemenu_ingame.lua): switches the render manager's layer flag to match whether the free
// camera is the current one (or on when the menu is not showing). Names and layouts are placeholders.
#include "base/reflection/UnkReflCast.h"
#include "game/UnkCameraCtrl.h"
#include "game/UnkGameManager.h"
#include "game/UnkGuiRoot.h"
#include "game/UnkRenderManager.h"
#include "types.h"

struct UnkMenuOwner_l188a08 {
    u8 unk_0x0[0x50];
    bool active;
};

bool fn_71011b3838(UnkGuiRoot* root);
bool fn_7100219d08(UnkRenderManager* self, u32 layer);
const base::reflection::CType* fn_71010eee94();  // CFreeCameraCtrl::refl_GetClass

void fn_7101188a08(UnkMenuOwner_l188a08* self) {
    bool want;
    if (!self->active && !fn_71011b3838(g_unk_717271e8f8)) {
        if (fn_7100219d08(g_unk_7101d47300, 0))
            return;
        want = true;
    } else {
        void* holder = fn_7100defcec(g_unk_7101d47310);
        UnkCameraCtrl* camera = holder ? fn_71010e2080(holder) : nullptr;
        want = camera && fn_710009d50c(camera->vf_0x0(), fn_71010eee94());
        if (want == fn_7100219d08(g_unk_7101d47300, 0))
            return;
    }
    fn_7100219cb0(g_unk_7101d47300, want, 0);
}
