// CNailongThornsAttack's unit (tools/tu_map.py): the attack's start. After the base start it keeps the owner's
// AI when it is a CNailongAIComponent (+0x60), sends the owner's character class one of two tracks (and, when
// a turn track plays, hands the owner's +0x298 a kind-5 parameter block), copies two values from the
// description (+0x28), and hooks the callback fn_710060dd9c (link at +0x30, handle at +0x48) up to the
// character class.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAbilityGhostAura.h"
#include "game/CAnimationComponent.h"
#include "game/UnkActor.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkAttack.h"
#include "game_s2/UnkParams.h"
#include "game_s2/WeakHandle.h"
#include "game/UnkActionSend.h"
#include "types.h"

using base::reflection::ReflectedObject;

void fn_710060dd9c();

// The kind-5 parameter block (game_s2/UnkParams.h) with its two optional values written out.
struct UnkThornsParams_l60b9b8 {
    void** vtable;
    u64 field_0x8;
    f32 speed;        // 0x10
    bool has_speed;   // 0x14
    u8 pad_0x15[3];
    f32 delay;        // 0x18
    bool has_delay;   // 0x1c
    u8 pad_0x1d[3];
    u64 field_0x20;
    u64 field_0x28;
    u8 field_0x30;
    u8 pad_0x31[3];
    u32 kind;         // 0x34
    u8 pad_0x38;
    u8 field_0x39;
    u8 pad_0x3a;
    u8 field_0x3b;
    u8 pad_0x3c;
    u8 field_0x3d;
};

struct UnkThornsDesc_l60b9b8 {
    u8 pad_0x0[0xec];
    bool field_0xec;
    u8 pad_0xed[0x118 - 0xed];
    u32 field_0x118;
};

struct UnkThornsLink_l60b9b8 {
    u8 pad_0x0[0x8];
    void* context;
    void (*callback)();
};

struct UnkNailongThornsAttack_l60b9b8 {
    void** vtable;
    UnkActor* owner;  // 0x8
    u8 pad_0x10[0x28 - 0x10];
    UnkThornsDesc_l60b9b8* desc;  // 0x28
    UnkThornsLink_l60b9b8 link;   // 0x30
    UnkWeakRef handle;            // 0x48
    u32 field_0x50;
    u32 pad_0x54;
    void* field_0x58;
    ReflectedObject* ai;            // 0x60
    u64 field_0x68;
    bool field_0x70;
    u8 pad_0x71[0x80 - 0x71];
    u32 field_0x80;
    u32 field_0x84;
    u32 field_0x88;
    u32 field_0x8c;
    bool field_0x90;
};
static_assert(__builtin_offsetof(UnkNailongThornsAttack_l60b9b8, field_0x90) == 0x90, "layout");

// Takes `link` off the class the attack's handle still refers to, and drops the handle.
static inline void Unhook(UnkNailongThornsAttack_l60b9b8* self, UnkThornsLink_l60b9b8* link) {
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

void fn_710060b9b8(UnkNailongThornsAttack_l60b9b8* self) {
    fn_71003608ac(reinterpret_cast<UnkAttackBase*>(self));
    self->field_0x50 = 0;
    ReflectedObject* ai = static_cast<ReflectedObject*>(self->owner->field_0x240);
    self->ai = ai && fn_710009d50c(ai->refl_GetDynamicClass(), fn_710061f464()) ? ai : nullptr;
    void* cls = self->owner->field_0x220;
    if (fn_710117b348(static_cast<UnkAnimationComponent*>(cls), fn_7100d2b3a8())) {
        UnkSendAction(cls, 0xb3feb6d516806342, 0xf4061ff25a2163d6, 10, base::global::timeline::AllLayers().bits);
        void* target = self->owner->field_0x298;
        UnkThornsParams_l60b9b8 params;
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
        UnkSendAction(cls, 0xcb24643fce5b5852, 0xf4061ff25a2163d6, 2, base::global::timeline::AllLayers().bits);
    }
    UnkThornsDesc_l60b9b8* desc = self->desc;
    self->field_0x70 = desc->field_0xec;
    self->field_0x68 = 8;
    self->field_0x84 = 0;
    self->field_0x88 = 0;
    self->field_0x8c = 1;
    self->field_0x90 = true;
    self->field_0x80 = desc->field_0x118;
    UnkActor* owner = self->owner;
    self->field_0x58 = owner->field_0x220;
    if (owner->field_0x220) {
        UnkThornsLink_l60b9b8* link = &self->link;
        link->context = self;
        link->callback = fn_710060dd9c;
        UnkWeakTarget* track = static_cast<UnkWeakTarget*>(owner->field_0x220);
        Unhook(self, link);
        if (track) {
            fn_7100316018(track, &self->handle);
            fn_710117b3e8(self->handle.handle ? self->handle.handle->target : nullptr, link);
        }
    }
}
