// CEnemyMovement's unit: start. Runs the base, caches a flag, hooks a callback up to the owner's
// track and, unless the manager is busy, notifies the subclass of the previous flag.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CAbilityGhostAura.h"
#include "game/CAnimationComponent.h"
#include "game/CCharacterMovement.h"
#include "game/CMovementComponent.h"
#include "game/UnkCoreXLink_A2_b73.h"
#include "game/UnkGameManager.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

struct UnkEnemyMovement_l0c90c0;
void fn_71010ce780();

struct UnkEnemyMovementVt_l0c90c0 {
    u8 pad_0x0[0x1e8];
    void (*notify)(UnkEnemyMovement_l0c90c0*, bool);
    u8 pad_0x1f0[0x338 - 0x1f0];
    void (*prepare)(UnkEnemyMovement_l0c90c0*);
};

struct UnkEnemyOwner_l0c90c0 {
    u8 pad_0x0[0x220];
    void* track;  // 0x220
};

struct UnkEnemyMovement_l0c90c0 {
    UnkEnemyMovementVt_l0c90c0* vtable;
    u8 pad_0x8[0x30 - 0x8];
    UnkEnemyOwner_l0c90c0* owner;  // 0x30
    u8 pad_0x38[0xf9 - 0x38];
    bool flag;  // 0xf9
    u8 pad_0xfa[0x1be8 - 0xfa];
    UnkCoreXLink_A2_b73 link;  // 0x1be8
    UnkWeakRef handle;  // 0x1c00
    u8 pad_0x1c08[1];
    bool started;  // 0x1c09
};

// Makes the movement's handle refer to `track` and registers `link` with it.
static inline void AttachLink_l0c90c0(UnkEnemyMovement_l0c90c0* self, UnkWeakTarget* track, UnkCoreXLink_A2_b73* link) {
    fn_7100316018(track, &self->handle);
    fn_710117b3e8(self->handle.handle ? self->handle.handle->target : nullptr, link);
}

void fn_71010c90c0(UnkEnemyMovement_l0c90c0* self) {
    fn_71009796dc(reinterpret_cast<UnkMove_b152*>(self));
    self->vtable->prepare(self);
    self->flag = fn_71010d0e38(reinterpret_cast<UnkMovement_71010d0e38*>(self));
    if (UnkWeakTarget* track = static_cast<UnkWeakTarget*>(self->owner->track)) {
        UnkCoreXLink_A2_b73* link = &self->link;
        link->context = self;
        link->callback = fn_71010ce780;
        if (WeakHandle* handle = self->handle.handle) {
            if (UnkWeakTarget* target = handle->target)
                fn_710117b3f0(target, link);
            ResetRef(&self->handle.handle);
        }
        AttachLink_l0c90c0(self, track, link);
    }
    if (!fn_7100deabe4(g_unk_7101d47310) && !fn_7100deac04(g_unk_7101d47310)) {
        self->vtable->notify(self, self->started);
        self->started = true;
    }
}
