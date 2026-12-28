// CNailongThornMovementComponent's unit (tools/tu_map.py): the thorn touches `other`. Its holder's actor or
// a second touch is no hit; an armed player sends the thorn back; anyone else takes the hit, the owner's
// timeline gets "onimpact" and the base test runs.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CProjectileMovement.h"
#include "game/CWeaponMovement.h"
#include "game/UnkGameManager.h"
#include "game/UnkNailongShotMovement.h"
#include "game/UnkTU2553.h"

extern const char g_unk_710164a300[] __attribute__((visibility("hidden")));

bool fn_71006234e8(UnkNailongShotMovement* self, UnkActor* other, void* a2, void* a3, UnkWeaponHitInfo* info,
                   void* a5) {
    UnkMagmaBallHolder* holder = self->holder;
    if ((holder ? holder->actor : nullptr) == other || self->done)
        return false;
    self->done = true;
    if (reinterpret_cast<UnkActor*>(fn_7100dec788(g_unk_7101d47310)) == other && !fn_7100ac79d8(self, other, info)) {
        UnkMagmaBallPlayerPart* part = fn_7100623810(other);
        if (part && part->armed) {
            self->BounceBack(g_unk_710164a300);
            if (!self->def->no_hit)
                self->vtbl->vf_0x2a8(self, other, info);
            return false;
        }
    }
    if (other) {
        self->hit.Set(info);
        self->field_0x3a8 = a5;
        fn_7100ac82c0(reinterpret_cast<UnkSplash_b59a4*>(self), other);
    }
    self->SendOnImpact();
    return fn_7100ac4ec0(reinterpret_cast<UnkObj*>(self), other, a2, a3, info, a5);
}
