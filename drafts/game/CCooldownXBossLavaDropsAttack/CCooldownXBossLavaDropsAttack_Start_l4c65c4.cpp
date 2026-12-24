// CCooldownXBossLavaDropsAttack's unit (tools/tu_map.py): starts the attack. The base starts, the state machine
// goes to state 1, the animation component gets the attack's listener, and the drop pattern is picked and its
// four tracks sent, each in the variant its flag selects.
// Inferred names, layouts and comments are unchecked unless marked.
#include "../../../src/game_s2/UnkSpitSend.h"
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAbilityGhostAura.h"
#include "game/CAnimationComponent.h"
#include "game/CCooldownXBossAttack.h"
#include "game/UnkActor.h"
#include "game/UnkXformNode.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::reflection::ReflectedObject;
using base::reflection::UnkReflTypeIdArg;

extern u64 g_unk_7101649ad0;  // reached through the GOT
extern u64 g_unk_7101649ad8;  // reached through the GOT

void fn_71004c94a4();

struct UnkMachine_l4c65c4;

struct UnkState_l4c65c4 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void OnEnter(s32 previous);
    virtual void OnExit(s32 next);

    UnkMachine_l4c65c4* machine;
    u32 id;
};

struct UnkMachine_l4c65c4 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void OnEntered(UnkState_l4c65c4* previous, UnkState_l4c65c4* next);
    virtual void OnExited(UnkState_l4c65c4* current, UnkState_l4c65c4* next);

    void* owner;
    UnkState_l4c65c4* current;
    UnkState_l4c65c4* previous;
    u32 count;
    u32 states[0x20];  // UnkState_l4c65c4* entries, 4-byte aligned
    u32 pending;
    bool busy;
    u8 pad_0xa9[0xb0 - 0xa9];

    UnkState_l4c65c4** States() { return reinterpret_cast<UnkState_l4c65c4**>(states); }

    // Looks up the registered state with `id`.
    bool Find(u32 id, UnkState_l4c65c4*& out) {
        UnkState_l4c65c4** p = States();
        UnkState_l4c65c4** end = p + count;
        while (p != end && (*p)->id != id)
            ++p;
        if (p == end)
            return false;
        out = *p;
        return out != nullptr;
    }

    void SwitchTo(u32 id) {
        if (current && current->id == id)
            return;
        UnkState_l4c65c4* next;
        if (!Find(id, next))
            return;
        if (current) {
            current->OnExit(id);
            OnExited(current, next);
        }
        previous = current;
        current = next;
        next->OnEnter(previous ? previous->id : 5);
        OnEntered(previous, next);
    }

    // Switches to the state `id` unless the machine is busy; `pending` holds it meanwhile.
    void Request(u32 id) {
        pending = id;
        if (busy)
            return;
        SwitchTo(id);
        pending = 5;
    }
};
static_assert(sizeof(UnkMachine_l4c65c4) == 0xb0, "layout");

struct UnkDropListener_l4c65c4 {
    void* vtable;
    void* context;
    void (*callback)();
};

struct UnkDropPatternInfo_l4c65c4 {
    u8 pad_0x0[0xc];
    u32 field_0xc;
};

struct UnkDropPattern_l4c65c4 {
    u8 pad_0x0[0x8];
    u32 flags[4];                      // 0x8: one per track
    UnkDropPatternInfo_l4c65c4* info;  // 0x18
};

UnkDropPattern_l4c65c4* fn_71004ae918(void* patterns, u32 id);

struct UnkDropSetup_l4c65c4 {
    u32 pattern;
    u8 pad_0x4[0xd0 - 0x4];
    base::math::Vector3 position;  // 0xd0
};

struct UnkDropAI_l4c65c4 : ReflectedObject {
    u8 pad_0x8[0x15750 - 0x8];
    UnkDropSetup_l4c65c4 setup;  // 0x15750
};
static_assert(__builtin_offsetof(UnkDropAI_l4c65c4, setup) == 0x15750, "layout");

struct UnkLavaDropsAttack_l4c65c4 {
    u8 pad_0x0[0x8];
    UnkActor* owner;
    u8 pad_0x10[0x68 - 0x10];
    UnkMachine_l4c65c4 machine;  // 0x68
    void* patterns;              // 0x118
    u8 pad_0x120[0x2f0 - 0x120];
    base::math::Vector3 position;  // 0x2f0
    u32 field_0x2fc;
    u32 field_0x300;
    UnkDropPattern_l4c65c4* pattern;  // 0x308
    u32 flags[4];                     // 0x310: the pattern's, one per track
    u8 pad_0x320[0x328 - 0x320];
    UnkDropListener_l4c65c4 listener;  // 0x328
    UnkWeakRef handle;                 // 0x340: the animation component listened to
};
static_assert(__builtin_offsetof(UnkLavaDropsAttack_l4c65c4, pattern) == 0x308, "layout");
static_assert(__builtin_offsetof(UnkLavaDropsAttack_l4c65c4, handle) == 0x340, "layout");

// Takes `listener` out of the list of the component the attack's handle refers to, then drops the handle.
static inline void UnhookListener(UnkLavaDropsAttack_l4c65c4* self, UnkDropListener_l4c65c4* listener) {
    if (WeakHandle* handle = self->handle.handle) {
        if (UnkWeakTarget* target = handle->target)
            fn_710117b3f0(target, listener);
        if (WeakHandle* p = self->handle.handle) {
            if (--p->ref_count == 0)
                p->vf_0x10();
            self->handle.handle = nullptr;
        }
    }
}

// Sends the drop track `kind` in the variant `flag` selects.
static inline void SendTrack(void* animation, u64 kind, u32 flag, UnkReflTypeIdArg& mode, UnkReflTypeIdArg& mask) {
    mode.id = 0;
    const u64& hash = flag == 0 ? g_unk_7101649ad0 : g_unk_7101649ad8;
    mask.id = base::global::timeline::AllLayers().bits;
    CAnimationComponent_SendActionToTrack(animation, hash, kind, &mode, &g_action_blend_time_default, &g_anim_time_ref_start, &mask);
}

void fn_71004c65c4(UnkLavaDropsAttack_l4c65c4* self) {
    fn_71004c1944(reinterpret_cast<UnkSelf_71004cb554*>(self));
    self->machine.Request(1);
    UnkDropAI_l4c65c4* object = static_cast<UnkDropAI_l4c65c4*>(self->owner->field_0x240);
    if (!object)
        return;
    UnkDropAI_l4c65c4* ai = fn_710009d50c(object->refl_GetDynamicClass(), fn_71004cf318()) ? object : nullptr;
    if (!ai)
        return;
    void* animation = self->owner->field_0x220;
    if (!animation)
        return;
    const UnkDropSetup_l4c65c4& setup = ai->setup;
    self->position = setup.position;
    UnkDropListener_l4c65c4* listener = &self->listener;
    listener->context = self;
    listener->callback = fn_71004c94a4;
    UnhookListener(self, listener);
    fn_7100316018(static_cast<UnkWeakTarget*>(animation), &self->handle);
    fn_710117b3e8(self->handle.handle ? self->handle.handle->target : nullptr, listener);
    self->field_0x2fc = 0;
    self->pattern = fn_71004ae918(self->patterns, setup.pattern);
    self->field_0x300 = self->pattern->info->field_0xc;

    UnkReflTypeIdArg mode1, mask1, mode2, mask2, mode3, mask3, mode4, mask4;
    self->flags[0] = self->pattern->flags[0];
    SendTrack(animation, 0x913c5999cc2002f8, self->flags[0], mode1, mask1);
    self->flags[1] = self->pattern->flags[1];
    SendTrack(animation, 0xfc0afa18dd48957d, self->flags[1], mode2, mask2);
    self->flags[2] = self->pattern->flags[2];
    SendTrack(animation, 0x8b59361142c681d2, self->flags[2], mode3, mask3);
    self->flags[3] = self->pattern->flags[3];
    SendTrack(animation, 0x8bb4f4733ec20d8c, self->flags[3], mode4, mask4);
}
