// CInfesterReloadAttack's unit (tools/tu_map.py): the attack's start: after the base (fn_71003608ac),
// keeps the object the owner (+0x8) tracks (+0x220) at +0x50 and, when there is one, hooks the callback
// fn_71005c5cfc (link at +0x30, handle at +0x48) up to it (as
// src/game/CChozoWarriorXGlaiveSpinAttack/UnkAttackTrackLink_b54.cpp); then hands the owner's navigation
// object (+0x298) a kind-5 parameter block (game_s2/UnkParams.h, fn_71006f4b0c with 1).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CAbilityGhostAura.h"
#include "game/CAnimationComponent.h"
#include "game/UnkActor.h"
#include "game/UnkAttack.h"
#include "game_s2/UnkParams.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

struct UnkAttackBase;
void fn_71005c5cfc();

struct UnkReloadTrackLink_A3_b73 {
    u8 pad_0x0[0x8];
    void* context;
    void (*callback)();
};

static inline UnkWeakTarget* Track_A3_b73(UnkActor* owner) {
    return static_cast<UnkWeakTarget*>(owner->field_0x220);
}

struct UnkReloadAttack_A3_b73 {
    u8 pad_0x0[0x8];
    UnkActor* owner;
    u8 pad_0x10[0x20];
    UnkReloadTrackLink_A3_b73 link;  // 0x30
    UnkWeakRef handle;           // 0x48
    UnkWeakTarget* field_0x50;
};

static inline void UnhookTrack_A3_b73(UnkReloadAttack_A3_b73* self, UnkReloadTrackLink_A3_b73* link) {
    if (WeakHandle* handle = self->handle.handle) {
        if (UnkWeakTarget* target = handle->target)
            fn_710117b3f0(target, link);
        if (WeakHandle* p = self->handle.handle) {
            if (--p->ref_count == 0)
                p->vf_0x10();
            self->handle.handle = nullptr;
        }
    }
}

void fn_71005c54e4(UnkReloadAttack_A3_b73* self) {
    fn_71003608ac(reinterpret_cast<UnkAttackBase*>(self));
    self->field_0x50 = Track_A3_b73(self->owner);
    if (Track_A3_b73(self->owner)) {
        UnkReloadTrackLink_A3_b73* link = &self->link;
        link->context = self;
        link->callback = fn_71005c5cfc;
        UnkWeakTarget* track = Track_A3_b73(self->owner);
        UnhookTrack_A3_b73(self, link);
        if (track) {
            fn_7100316018(track, &self->handle);
            fn_710117b3e8(self->handle.handle ? self->handle.handle->target : nullptr, link);
        }
    }
    void* nav = self->owner->field_0x298;
    UnkParams params;
    params.field_0x30 = 0;
    params.field_0x1c = 0;
    __builtin_memset(params.field_0x20, 0, 16);
    params.vtable = g_unk_7101a25b10 + 2;
    __builtin_memset(params.field_0x8, 0, 13);
    params.field_0x39 = 0;
    params.field_0x3b = 0;
    params.field_0x3d = 0;
    params.field_0x34 = 5;
    fn_71006f4b0c(nav, &params, 1);
}
