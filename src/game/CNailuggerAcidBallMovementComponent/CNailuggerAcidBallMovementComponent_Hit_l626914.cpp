// CNailuggerAcidBallMovementComponent's unit (tools/tu_map.py): the acid ball touches `other`. Its holder's
// actor or a second touch is no hit; an armed player sends the ball back; anyone else takes the hit, which a
// Nailong AI is told of, the owner's timeline gets "onimpact" and the base test runs.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CProjectileMovement.h"
#include "game/CWeaponMovement.h"
#include "game/UnkGameManager.h"
#include "game/UnkNailongShotMovement.h"
#include "game/UnkTU2553.h"

extern const char g_unk_710164a30c[] __attribute__((visibility("hidden")));

struct UnkAcidBallListener_l626914;

struct UnkAcidBallListenerVtbl_l626914 {
    void* slots[0x90 / 8];
    void (*vf_0x90)(UnkAcidBallListener_l626914* self, UnkActor* owner, UnkActor* other);
};

struct UnkAcidBallListener_l626914 {
    UnkAcidBallListenerVtbl_l626914* vtbl;
};

struct UnkAcidBallAI_l626914 {
    virtual const base::reflection::CType* vf_0x0();
    u8 pad_0x8[0x146c8 - 0x8];
    UnkAcidBallListener_l626914 listener;  // 0x146c8
};

bool fn_7100626914(UnkNailongShotMovement* self, UnkActor* other, void* a2, void* a3, UnkWeaponHitInfo* info,
                   void* a5) {
    UnkMagmaBallHolder* holder = self->holder;
    if ((holder ? holder->actor : nullptr) == other || self->done)
        return false;
    self->done = true;
    if (reinterpret_cast<UnkActor*>(fn_7100dec788(g_unk_7101d47310)) == other && !fn_7100ac79d8(self, other, info)) {
        UnkMagmaBallPlayerPart* part = fn_7100623810(other);
        if (part && part->armed) {
            self->BounceBack(g_unk_710164a30c);
            if (!self->def->no_hit)
                self->vtbl->vf_0x2a8(self, other, info);
            return false;
        }
    }
    if (other) {
        self->hit.Set(info);
        if (fn_7100ac82c0(reinterpret_cast<UnkSplash_b59a4*>(self), other) == 1 && self->holder &&
            self->holder->actor) {
            auto* ai = static_cast<UnkAcidBallAI_l626914*>(self->holder->actor->field_0x240);
            if (ai && fn_710009d50c(ai->vf_0x0(), fn_710061f464()))
                ai->listener.vtbl->vf_0x90(&ai->listener, self->owner, other);
        }
    }
    self->SendOnImpact();
    return fn_7100ac4ec0(reinterpret_cast<UnkObj*>(self), other, a2, a3, info, a5);
}
