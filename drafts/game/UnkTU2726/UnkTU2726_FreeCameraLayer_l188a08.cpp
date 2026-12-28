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

static inline bool IsFreeCameraCurrent() {
    CCameraComponent* holder = fn_7100defcec(g_unk_7101d47310);
    if (!holder)
        return false;
    UnkCameraCtrl* camera = fn_71010e2080(holder);
    return camera && fn_710009d50c(camera->vf_0x0(), fn_71010eee94());
}

static inline void SetFlag(bool want) {
    if (want != fn_7100219d08(g_unk_7101d47300, 0))
        fn_7100219cb0(g_unk_7101d47300, want, 0);
}

void fn_7101188a08(UnkMenuOwner_l188a08* self) {
    if (self->field_0x50 || fn_71011b3838(g_unk_717271e8f8))
        SetFlag(IsFreeCameraCurrent());
    else
        SetFlag(true);
}
