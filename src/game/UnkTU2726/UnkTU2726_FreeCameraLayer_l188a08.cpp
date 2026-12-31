// Unit 2726 (gui/scripts/msemenu_ingame.lua): keeps the render manager's first layer flag on when the menu shows
// with the free camera current, or is not showing at all.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/UnkCameraCtrl.h"
#include "game/UnkGameManager.h"
#include "game/UnkGuiRoot.h"
#include "game/UnkRenderManager.h"
#include "game/UnkTU2744.h"
#include "types.h"

struct UnkMenuOwner_l188a08 {
    u8 pad_0x0[0x50];
    bool field_0x50;
};

bool fn_7100219d08(UnkRenderManager* p0, u32 p1);

// Whether the first layer's flag differs from `want`.
static inline bool LayerDiffers(bool want) {
    return want != fn_7100219d08(g_unk_7101d47300, 0);
}

struct UnkIngameMenu_l18977c;
void fn_7101188a08(UnkIngameMenu_l18977c* menu) {
    UnkMenuOwner_l188a08* self = reinterpret_cast<UnkMenuOwner_l188a08*>(menu);
    bool want;
    bool change;
    if (self->field_0x50 || fn_71011b3838(g_unk_717271e8f8)) {
        if (CCameraComponent* holder = fn_7100defcec(g_unk_7101d47310)) {
            if (UnkCameraCtrl* camera = fn_71010e2080(holder)) {
                want = fn_710009d50c(camera->vf_0x0(), fn_71010eee94());
                change = LayerDiffers(want);
            } else {
                want = false;
                change = LayerDiffers(want);
            }
        } else {
            want = false;
            change = LayerDiffers(want);
        }
    } else {
        want = true;
        change = LayerDiffers(want);
    }
    if (change)
        fn_7100219cb0(g_unk_7101d47300, want, 0);
}
