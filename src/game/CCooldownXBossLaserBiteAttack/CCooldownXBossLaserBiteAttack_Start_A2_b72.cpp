// CCooldownXBossLaserBiteAttack's unit (tools/tu_map.py): the attack's start, as fn_71004c98dc
// (src/game/CChozoWarriorXGlaiveSpinAttack/UnkAttackTrackLink_b54.cpp): after fn_71004c1944 and setting +0x70
// to -1 and clearing +0x74, hooks the callback fn_71004c31f8 (link at +0x78, handle at +0x90) up to the object the owner (+0x8)
// tracks at +0x220.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CAbilityGhostAura.h"
#include "game/CAnimationComponent.h"
#include "game/CCooldownXBossAttack.h"
#include "game/UnkActor.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

struct UnkSelf_71004cb554;
bool fn_71004c31f8(void*, void*);

struct UnkLaserBiteTrackLink_A2_b72 {
    u8 pad_0x0[0x8];
    void* context;
    void (*callback)();
};

struct UnkLaserBiteStart_A2_b72 {
    u8 pad_0x0[0x8];
    UnkActor* owner;
    u8 pad_0x10[0x60];
    f32 field_0x70;
    bool field_0x74;
    u8 pad_0x75[0x3];
    UnkLaserBiteTrackLink_A2_b72 link;  // 0x78
    UnkWeakRef handle;         // 0x90
};

void CCooldownXBossLaserBiteAttack_Start(UnkLaserBiteStart_A2_b72* self) {
    fn_71004c1944(reinterpret_cast<UnkSelf_71004cb554*>(self));
    self->field_0x70 = -1.0f;
    self->field_0x74 = false;
    UnkLaserBiteTrackLink_A2_b72* link = &self->link;
    link->context = self;
    link->callback = reinterpret_cast<void (*)()>(&fn_71004c31f8);
    UnkWeakTarget* track = static_cast<UnkWeakTarget*>(self->owner->field_0x220);
    if (WeakHandle* handle = self->handle.handle) {
        if (UnkWeakTarget* target = handle->target)
            fn_710117b3f0(target, link);
        if (WeakHandle* p = self->handle.handle) {
            if (--p->ref_count == 0)
                p->vf_0x10();
            self->handle.handle = nullptr;
        }
    }
    if (!track)
        return;
    // &self->handle is computed at the call, not carried in a register from the release above
    asm("" : "+r"(self));
    fn_7100316018(track, &self->handle);
    fn_710117b3e8(self->handle.handle ? self->handle.handle->target : nullptr, link);
}
