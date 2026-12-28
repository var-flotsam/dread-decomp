// CBigFistAttack's unit (tools/tu_map.py): the attack's start: after the base (fn_71003608ac) sets +0x30 to
// 1, gives the owner's (+0x8) AI (+0x240) value 1 (fn_710111094c), hooks the callback fn_71003e181c (link at
// +0x38, handle at +0x50) up to the object the owner tracks (+0x220), as
// src/game/CChozoWarriorXGlaiveSpinAttack/UnkAttackTrackLink_b54.cpp; when the AI is a CBigFistAIComponent
// whose flag at +0x14a28 is set, clears it and has the tracked object run 0xf4061ff25a2163d6 for 30
// (fn_7101178010). +0x58 records whether that happened.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAbilityGhostAura.h"
#include "game/CAnimationComponent.h"
#include "game/UnkActor.h"
#include "game/UnkAttack.h"
#include "game/UnkTU2702.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::reflection::ReflectedObject;

struct UnkAttackBase;
void fn_71003e181c();

struct UnkBigFistTrackLink_A2_b72 {
    u8 pad_0x0[0x8];
    void* context;
    void (*callback)();
};

struct UnkBigFistStart_A2_b72 {
    u8 pad_0x0[0x8];
    UnkActor* owner;
    u8 pad_0x10[0x20];
    u32 field_0x30;
    u8 pad_0x34[0x4];
    UnkBigFistTrackLink_A2_b72 link;  // 0x38
    UnkWeakRef handle;            // 0x50
    bool field_0x58;
};

static inline ReflectedObject* Ai_A2_b72(UnkActor* owner) { return static_cast<ReflectedObject*>(owner->field_0x240); }

struct UnkBigFistAI_A2_b72 {
    u8 pad_0x0[0x14a28];
    bool field_0x14a28;  // 0x14a28
};

// Takes the link off the object the handle refers to, if any, and drops the handle.
static inline void UnhookTrackLink_A2_b72(UnkBigFistStart_A2_b72* self, UnkBigFistTrackLink_A2_b72* link) {
    if (WeakHandle* handle = self->handle.handle) {
        if (UnkWeakTarget* target = handle->target)
            fn_710117b3f0(target, link);
        ResetRef(&self->handle.handle);
    }
}

void fn_71003e0aac(UnkBigFistStart_A2_b72* self) {
    fn_71003608ac(reinterpret_cast<UnkAttackBase*>(self));
    self->field_0x30 = 1;
    fn_710111094c(Ai_A2_b72(self->owner), 1);
    UnkBigFistTrackLink_A2_b72* link = &self->link;
    link->context = self;
    link->callback = fn_71003e181c;
    UnkWeakTarget* track = static_cast<UnkWeakTarget*>(self->owner->field_0x220);
    UnhookTrackLink_A2_b72(self, link);
    if (track) {
        fn_7100316018(track, &self->handle);
        fn_710117b3e8(self->handle.handle ? self->handle.handle->target : nullptr, link);
    }
    bool fired = false;
    ReflectedObject* ai = Ai_A2_b72(self->owner);
    if (ai && fn_710009d50c(ai->refl_GetDynamicClass(), fn_71003e70dc())) {
        UnkBigFistAI_A2_b72* big_fist = reinterpret_cast<UnkBigFistAI_A2_b72*>(ai);
        if (big_fist->field_0x14a28) {
            fn_7101178010(self->owner->field_0x220, 0xf4061ff25a2163d6ull, false, 30.0f);
            big_fist->field_0x14a28 = false;
            fired = true;
        }
    }
    self->field_0x58 = fired;
}
