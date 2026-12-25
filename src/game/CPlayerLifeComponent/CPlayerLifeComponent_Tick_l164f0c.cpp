// CPlayerLifeComponent's unit (tools/tu_map.py unit 2716): counts down the hit flash and the grace
// period, and switches the low-life timeline ids on the model updater.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CPlayerLifeComponent.h"
#include "game/UnkPlayerLife_ovb0049.h"
#include "game/UnkTU2523.h"
#include "game/UnkTU39.h"
#include "game/UnkTimelineComponent.h"
#include "types.h"

using base::reflection::ReflectedObject;

// Ends the grace period and clears the timeline ids it set.
static inline void ClearGrace(UnkPlayerLife_ovb0049* self) {
    self->field_0x334 = 0.0f;
    self->field_0x340 = 0;
    self->field_0x344 = 0;
    fn_7100d7c94c(self->Actor(), &g_unk_710164d058);
    fn_7100d7c94c(self->Actor(), &g_unk_710164d060);
    if (!self->flag_0x348)
        fn_7100d7c94c(self->Actor(), &g_unk_710164d050);
}

// Turns the hit flash on unless it is on already or the player is dead.
static inline void ShowFlash(UnkPlayerLife_ovb0049* self) {
    if (self->flag_0x348 != true && self->state != 2) {
        self->flag_0x348 = true;
        fn_7100d7c828(self->Actor(), &g_unk_710164d050, false);
    }
}

void fn_7101164f0c(UnkPlayerLife_ovb0049* self, f32 dt) {
    // The hit flash.
    if (self->field_0x338 > 0.0f) {
        self->field_0x338 -= dt;
        if (self->field_0x338 <= 0.0f) {
            if (fn_710002fb70(self->timer_0x248))
                fn_710002fa90(self->timer_0x248);
            self->field_0x338 = 0.0f;
            if (self->flag_0x348) {
                self->flag_0x348 = false;
                fn_7100d7c94c(self->Actor(), &g_unk_710164d050);
                self->field_0x338 = 0.0f;
            }
        }
    }

    // The grace period.
    if (!(self->field_0x334 > 0.0f))
        return;
    self->field_0x334 -= dt;
    if (self->field_0x334 <= 0.0f) {
        self->field_0x334 = 0.0f;
        self->field_0x340 = 0;
    }
    self->field_0x33c += dt;

    ReflectedObject* updater = self->actor->model_updater;
    if (!updater || !fn_710009d50c(updater->refl_GetDynamicClass(), fn_7100939af4()))
        return;

    if (self->field_0x334 <= 0.0f) {
        ClearGrace(self);
        if (self->field_0x338 > 0.0f) {
            self->field_0x338 += 0.1f;
            ShowFlash(self);
        }
        return;
    }

    s32 mode;
    switch (self->field_0x340) {
    case 1:
        mode = self->field_0x334 <= self->owner->field_0xa4 - self->field_0x308 ? 1 : 2;
        break;
    case 2:
        mode = 1;
        break;
    default:
        mode = 0;
        break;
    }
    if (self->field_0x344 == mode)
        return;
    self->field_0x344 = mode;
    switch (mode) {
    case 0:
        fn_7100d7c94c(self->Actor(), &g_unk_710164d058);
        fn_7100d7c94c(self->Actor(), &g_unk_710164d060);
        break;
    case 1:
        fn_7100d7c94c(self->Actor(), &g_unk_710164d058);
        fn_7100d7c828(self->Actor(), &g_unk_710164d060, false);
        break;
    case 2:
        fn_7100d7c94c(self->Actor(), &g_unk_710164d060);
        fn_7100d7c828(self->Actor(), &g_unk_710164d058, false);
        break;
    }
}
