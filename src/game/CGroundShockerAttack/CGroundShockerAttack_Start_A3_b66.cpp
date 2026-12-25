// CGroundShockerAttack's unit (tools/tu_map.py unit 856): its start (fn_71005a0af4). After the base
// (fn_71003608ac) it sets the pair at +0x30 to (0, 1); when the owner tracks an object (+0x220) it
// hooks the callback fn_71005a178c up to it (link at +0x40, as in
// src/game/CChozoWarriorXGlaiveSpinAttack/UnkAttackTrackLink_b54.cpp); then both values at +0x38 are
// -1.0f.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CAbilityGhostAura.h"
#include "game/CAnimationComponent.h"
#include "game/UnkAttack.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

struct UnkAttackBase;
void fn_71005a178c();

struct UnkGroundShockerLink_A3_b66 {
    u8 pad_0x0[0x8];
    void* context;
    void (*callback)();
};

struct UnkGroundShockerAttack_A3_b66 {
    u8 pad_0x0[0x8];
    char* owner;
    u8 pad_0x10[0x20];
    u32 field_0x30;
    u32 field_0x34;
    f32 field_0x38;
    f32 field_0x3c;
    UnkGroundShockerLink_A3_b66 link;  // +0x40
    UnkWeakRef handle;             // +0x58
};

// Unregisters `link` from what `slot` refers to and drops the reference.
static inline void DisconnectTrackLink_A3_b66(WeakHandle** slot, UnkGroundShockerLink_A3_b66* link) {
    if (WeakHandle* handle = *slot) {
        if (UnkWeakTarget* target = handle->target)
            fn_710117b3f0(target, link);
        ResetRef(slot);
    }
}

// Makes the attack's handle refer to `track` and registers `link` with it.
static inline void ConnectTrackLink_A3_b66(UnkGroundShockerAttack_A3_b66* self, UnkWeakTarget* track, UnkGroundShockerLink_A3_b66* link) {
    fn_7100316018(track, &self->handle);
    fn_710117b3e8(self->handle.handle ? self->handle.handle->target : nullptr, link);
}

void fn_71005a0af4(UnkGroundShockerAttack_A3_b66* self) {
    UnkAttackBase* base = reinterpret_cast<UnkAttackBase*>(self);
    fn_71003608ac(base);
    self->field_0x30 = 0;
    self->field_0x34 = 1;
    if (base->field_0x8->field_0x220) {
        UnkGroundShockerLink_A3_b66* link = &self->link;
        link->context = self;
        link->callback = fn_71005a178c;
        UnkWeakTarget* track = static_cast<UnkWeakTarget*>(base->field_0x8->field_0x220);
        DisconnectTrackLink_A3_b66(&self->handle.handle, link);
        if (track)
            ConnectTrackLink_A3_b66(self, track, link);
    }
    self->field_0x38 = -1.0f;
    self->field_0x3c = -1.0f;
}
