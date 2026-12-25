// CEnemyMovement's unit: start. Runs the base, caches a flag, hooks a callback up to the owner's
// track and, unless the manager is busy, notifies the subclass of the previous flag.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CAbilityGhostAura.h"
#include "game/CAnimationComponent.h"
#include "game/CCharacterMovement.h"
#include "game/CMovementComponent.h"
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

struct UnkEnemyLink_l0c90c0 {
    u8 pad_0x0[0x8];
    void* context;
    void (*callback)();
};

struct UnkEnemyMovement_l0c90c0 {
    UnkEnemyMovementVt_l0c90c0* vtable;
    u8 pad_0x8[0x30 - 0x8];
    UnkEnemyOwner_l0c90c0* owner;  // 0x30
    u8 pad_0x38[0xf9 - 0x38];
    bool flag;  // 0xf9
    u8 pad_0xfa[0x1be8 - 0xfa];
    UnkEnemyLink_l0c90c0 link;  // 0x1be8
    UnkWeakRef handle;  // 0x1c00
    u8 pad_0x1c08[1];
    bool started;  // 0x1c09
};

// Unregisters `link` from what `slot` refers to and drops the reference.
static inline void DisconnectLink_l0c90c0(WeakHandle** slot, UnkEnemyLink_l0c90c0* link) {
    if (WeakHandle* handle = *slot) {
        if (UnkWeakTarget* target = handle->target)
            fn_710117b3f0(target, link);
        ResetRef(slot);
    }
}

// NON_MATCHING(functional): Operations differ from the original; behaves the same on every input tools/equiv_test.py --any-kind tried, with full coverage. Owes a match.
void fn_71010c90c0(UnkEnemyMovement_l0c90c0* self) {
    fn_71009796dc(reinterpret_cast<UnkMove_b152*>(self));
    self->vtable->prepare(self);
    self->flag = fn_71010d0e38(reinterpret_cast<UnkMovement_71010d0e38*>(self));
    if (UnkWeakTarget* track = static_cast<UnkWeakTarget*>(self->owner->track)) {
        UnkEnemyLink_l0c90c0* link = &self->link;
        link->context = self;
        link->callback = fn_71010ce780;
        if (self->handle.handle) {
            if (self->handle.handle->target)
                fn_710117b3f0(self->handle.handle->target, link);
            if (self->handle.handle) {
                if (--self->handle.handle->ref_count == 0)
                    self->handle.handle->vf_0x10();
                self->handle.handle = nullptr;
            }
        }
        fn_7100316018(track, &self->handle);
        fn_710117b3e8(self->handle.handle ? self->handle.handle->target : nullptr, link);
    }
    if (!fn_7100deabe4(g_unk_7101d47310) && !fn_7100deac04(g_unk_7101d47310)) {
        self->vtable->notify(self, self->started);
        self->started = true;
    }
}
