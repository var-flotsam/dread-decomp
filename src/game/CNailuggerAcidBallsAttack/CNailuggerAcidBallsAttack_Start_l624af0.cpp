// CNailuggerAcidBallsAttack's unit (tools/tu_map.py): the attack's start. After the base start it sends the
// owner's animation one of two tracks (and, when a turn track plays, hands the owner's +0x298 a kind-5 parameter
// block), clears the attack's counters, keeps the owner's AI when it is a CNailongAIComponent and its animation, and
// hooks the callback fn_7100625b98 (link at +0x30, handle at +0x48) up to the animation.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAbilityGhostAura.h"
#include "game/CAnimationComponent.h"
#include "game/UnkActionSend.h"
#include "game/UnkActor.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkAttack.h"
#include "game_s2/UnkParams.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::reflection::ReflectedObject;

void fn_7100625b98();

// The kind-5 parameter block (game_s2/UnkParams.h) with its two optional values written out.
struct UnkAcidBallsParams_l624af0 {
    void** vtable;
    u64 field_0x8;
    f32 speed;       // 0x10
    bool has_speed;  // 0x14
    u8 pad_0x15[3];
    f32 delay;       // 0x18
    bool has_delay;  // 0x1c
    u8 pad_0x1d[3];
    u64 field_0x20;
    u64 field_0x28;
    u8 field_0x30;
    u8 pad_0x31[3];
    u32 kind;  // 0x34
    u8 pad_0x38;
    u8 field_0x39;
    u8 pad_0x3a;
    u8 field_0x3b;
    u8 pad_0x3c;
    u8 field_0x3d;
};

struct UnkAcidBallsLink_l624af0 {
    u8 pad_0x0[0x8];
    void* context;
    void (*callback)();
};

struct UnkAcidBallsAttack_l624af0 {
    void** vtable;
    UnkActor* owner;  // 0x8
    u8 pad_0x10[0x20];
    UnkAcidBallsLink_l624af0 link;  // 0x30
    UnkWeakRef handle;              // 0x48
    u32 state;                      // 0x50
    u8 pad_0x54[4];
    void* animation;      // 0x58
    ReflectedObject* ai;  // 0x60
    u32 field_0x68;
    bool field_0x6c;
    u8 pad_0x6d[3];
    u64 field_0x70;
    u64 field_0x78;
};
static_assert(__builtin_offsetof(UnkAcidBallsAttack_l624af0, field_0x78) == 0x78, "");

// Takes `link` off the animation the attack's handle still refers to, and drops the handle.
static inline void Unhook(UnkAcidBallsAttack_l624af0* self, UnkAcidBallsLink_l624af0* link) {
    WeakHandle* handle = self->handle.handle;
    if (!handle)
        return;
    if (UnkWeakTarget* target = handle->target)
        fn_710117b3f0(target, link);
    if (WeakHandle* p = self->handle.handle) {
        if (--p->ref_count == 0)
            p->vf_0x10();
        self->handle.handle = nullptr;
    }
}

void fn_7100624af0(UnkAcidBallsAttack_l624af0* self) {
    fn_71003608ac(reinterpret_cast<UnkAttackBase*>(self));
    self->state = 0;
    void* animation = self->owner->field_0x220;
    if (fn_710117b348(static_cast<UnkAnimationComponent*>(animation), fn_7100d2b3a8())) {
        UnkSendAction(animation, 0xb3feb6d516806342, 0xf4061ff25a2163d6, 10, base::global::timeline::AllLayers().bits);
        void* target = self->owner->field_0x298;
        UnkAcidBallsParams_l624af0 params;
        params.field_0x30 = 0;
        params.field_0x20 = 0;
        params.field_0x28 = 0;
        params.vtable = g_unk_7101a25b10 + 2;
        params.field_0x8 = 0;
        params.field_0x39 = 0;
        params.field_0x3b = 0;
        params.field_0x3d = 0;
        params.delay = 0.0f;
        params.kind = 5;
        params.has_delay = true;
        params.speed = 1.0f;
        params.has_speed = true;
        fn_71006f4b0c(target, &params, 1);
    } else {
        UnkSendAction(animation, 0xcb24643fce5b5852, 0xf4061ff25a2163d6, 2, base::global::timeline::AllLayers().bits);
    }

    self->field_0x6c = false;
    self->field_0x68 = 0;
    self->field_0x70 = 0;
    self->field_0x78 = 0;
    ReflectedObject* ai = static_cast<ReflectedObject*>(self->owner->field_0x240);
    self->ai = ai && fn_710009d50c(ai->refl_GetDynamicClass(), fn_710061f464()) ? ai : nullptr;
    UnkActor* owner = self->owner;
    self->animation = owner->field_0x220;
    if (owner->field_0x220) {
        UnkAcidBallsLink_l624af0* link = &self->link;
        link->context = self;
        link->callback = fn_7100625b98;
        UnkWeakTarget* track = static_cast<UnkWeakTarget*>(owner->field_0x220);
        Unhook(self, link);
        if (track) {
            fn_7100316018(track, &self->handle);
            fn_710117b3e8(self->handle.handle ? self->handle.handle->target : nullptr, link);
        }
    }
}
