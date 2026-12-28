// behaviortree::CEmmySearchingAction's unit (tools/tu_map.py unit 805): the look-around at a search stop, which
// plays the movement's pending target animation or a look animation.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAbilityGhostAura.h"
#include "game/CAnimationComponent.h"
#include "game/CCharacterMovement.h"
#include "game/CEmmyMovement.h"
#include "game/CEnemyMovement.h"
#include "game/UnkActionSend.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkObject_0x100.h"
#include "game/UnkTU1444.h"
#include "game/UnkTU376.h"
#include "game/behaviortree/CEmmySearchingAction.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

struct UnkEmmySearchingAction_b63a3;

// The movement's pending target: its animation id at +0x38 and whether it is to be played (+0x4c).
struct UnkEmmyTarget_l51c018 {
    u8 pad_0x0[0x38];
    base::global::StringPoolEntry* name;  // 0x38
    u8 pad_0x40[0xc];
    bool play;  // 0x4c
    u8 pad_0x4d[0xb3];

    UnkEmmyTarget_l51c018() { fn_71002b57bc(Object()); }
    ~UnkEmmyTarget_l51c018() { fn_71002b6094(Object()); }
    void Assign(const UnkObject_0x100* other) { fn_71002b5c90(Object(), other); }
    UnkObject_0x100* Object() { return reinterpret_cast<UnkObject_0x100*>(this); }
};

struct UnkEmmyMovement_l51c018 : UnkEmmyMovement {
    u8 pad_0x9e8[0xdb8];
    u8 event[0xd0];          // 0x17a0
    u8 target[0x100];        // 0x1870
    bool hasTarget;          // 0x1970
    u8 pad_0x1971[0x32];
    bool locked;  // 0x19a3
};
static_assert(__builtin_offsetof(UnkEmmyMovement_l51c018, locked) == 0x19a3, "layout");

struct UnkEmmyActor_l51c018 {
    u8 pad_0x0[0x1f0];
    UnkEmmyMovement_l51c018* movement;  // 0x1f0
    u8 pad_0x1f8[0x28];
    UnkWeakTarget* animation;  // 0x220
    u8 pad_0x228[0x18];
    base::reflection::ReflectedObject* ai;  // 0x240
};

// A listener on an animation: the callback with its context, and the weak handle of what it listens to.
struct UnkEmmyAnimLink_l51c018 {
    u8 pad_0x0[0x8];
    void* context;
    void (*callback)();
    UnkWeakRef ref;  // 0x18

    // Stops listening to the animation the handle points at, and drops the handle.
    void Detach() {
        if (WeakHandle* handle = ref.handle) {
            if (UnkWeakTarget* target = handle->target)
                fn_710117b3f0(target, this);
            ResetRef(&ref.handle);
        }
    }
    // Listens to `animation` instead.
    void Attach(UnkWeakTarget* animation) {
        Detach();
        if (animation) {
            fn_7100316018(animation, &ref);
            fn_710117b3e8(ref.handle ? ref.handle->target : nullptr, this);
        }
    }
};

// What the action remembers of the target it played: the flag and the animation id (packed: it starts at
// +0x12b36 of the action).
struct UnkEmmyPlayedTarget_l51c018 {
    bool played;  // 0x12b36
    u8 pad_0x1;
    u64 animation;  // 0x12b38

    void Set(const UnkEmmyTarget_l51c018& target) {
        played = true;
        animation = target.name->Key();
    }
} __attribute__((packed));

// The action as this function uses it.
struct UnkEmmySearchingAction_l51c018 {
    u8 pad_0x0[0x18];
    UnkEmmyActor_l51c018* actor;  // 0x18
    u8 pad_0x20[0x20];
    UnkEmmyAnimLink_l51c018 link;  // 0x40
    u8 pad_0x60[0x12ad6];
    UnkEmmyPlayedTarget_l51c018 playedTarget;  // 0x12b36
};
static_assert(__builtin_offsetof(UnkEmmySearchingAction_l51c018, playedTarget.animation) == 0x12b38, "layout");

// Copies the movement's pending target into `target`; true when there is one to play.
static inline bool TakeTarget_l51c018(const bool& hasTarget, const u8* source, UnkEmmyTarget_l51c018* target) {
    if (!hasTarget)
        return false;
    target->Assign(reinterpret_cast<const UnkObject_0x100*>(source));
    return hasTarget && target->play;
}

// Listens to `animation` in place of the one the handle points at.
static inline void Listen_l51c018(UnkEmmySearchingAction_l51c018* self, UnkWeakTarget* animation) {
    self->link.context = self;
    self->link.callback = fn_710051d568;
    self->link.Attach(animation);
}

void fn_710051c018(UnkEmmySearchingAction_b0068* action, bool* fromTarget, bool* played) {
    UnkEmmySearchingAction_l51c018* self = reinterpret_cast<UnkEmmySearchingAction_l51c018*>(action);
    *played = false;
    *fromTarget = false;
    base::reflection::ReflectedObject* ai = self->actor->ai;
    if (!ai || !fn_710009d50c(ai->refl_GetDynamicClass(), fn_710053b934()))
        return;
    UnkWeakTarget* animation = self->actor->animation;
    UnkEmmyMovement_l51c018* movement = self->actor->movement;
    if (movement && !fn_710009d50c(movement->vf_0x0(), fn_710057134c()))
        movement = nullptr;

    if (fn_71010cc3a4(movement) == 4) {
        const bool& hasTarget = movement->hasTarget;
        UnkEmmyTarget_l51c018 target;
        if (movement->locked ||
            fn_710117b348(reinterpret_cast<UnkAnimationComponent*>(animation), fn_7100c0f988())) {
            fn_7100974798(reinterpret_cast<UnkUnit1444_Event*>(movement->event), 1);
        } else if (TakeTarget_l51c018(hasTarget, movement->target, &target)) {
            self->playedTarget.Set(target);
            Listen_l51c018(self, animation);
            *played = true;
            *fromTarget = true;
            return;
        }
    }

    if (fn_71010cc3a4(movement) == 1) {
        bool sent;
        if (fn_7100979ef0(movement)) {
            sent = UnkSendAction(animation, 0x33723105a0f4830b, 0xf4061ff25a2163d6, 0,
                                 base::global::timeline::AllLayers().bits);
        } else if (!fn_71005717d4(movement, movement->field_0x9e4)) {
            sent = UnkSendAction(animation, 0x7a4ea211f0e3ce50, 0xf4061ff25a2163d6, 0,
                                 base::global::timeline::AllLayers().bits);
        } else {
            sent = UnkSendAction(animation, 0x0318db99da3da690, 0xf4061ff25a2163d6, 0,
                                 base::global::timeline::AllLayers().bits);
        }
        if (sent) {
            Listen_l51c018(self, animation);
            *played = true;
            return;
        }
    }
    fn_7100519b48(reinterpret_cast<UnkEmmySearchingAction_b63a3*>(self));
}
