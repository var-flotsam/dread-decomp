// CCapsuleUsableComponent's unit (1584): the capsule's use. Once usable and not yet used, plays the first
// linked actor's action, listens to that actor's animation and plays the second linked actor's action; without
// a first actor to animate it calls its slot 0x2b8.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/CountedRef.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/CAbilityGhostAura.h"
#include "game/CAnimationComponent.h"
#include "game/UnkActionSend.h"
#include "game/UnkTU437.h"
#include "game_s2/UnkRefPtr.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

void fn_7100a78e44(void* context);

struct UnkCapsuleActor_la787cc {
    u8 pad_0x0[0x220];
    UnkWeakTarget* animation;  // 0x220
};

struct UnkCapsuleActorHandle_la787cc {
    u8 pad_0x0[0x10];
    UnkCapsuleActor_la787cc* actor;  // 0x10
};

// A counted reference to the actor's weak handle (a base::CountedRef).
struct UnkCapsuleTarget_la787cc {
    UnkCapsuleActorHandle_la787cc* ptr;
};

// A link to an actor, resolved from its source on first use.
struct UnkCapsuleActorLink_la787cc {
    u8 pad_0x0[0x8];
    u8 source[0x28];  // 0x8
    u32 state;        // 0x30: 1 to resolve, 2 resolved
    u32 pad_0x34;
    UnkCapsuleTarget_la787cc target;  // 0x38

    UnkCapsuleActor_la787cc* Actor() {
        if (state == 1) {
            {
                base::UnkRefPtrMember fresh = fn_7100353be8(source);
                fn_710031d208(reinterpret_cast<base::CountedRef*>(&target),
                              reinterpret_cast<const base::CountedRef*>(&fresh));
            }
            state = 2;
        }
        return target.ptr ? target.ptr->actor : nullptr;
    }
};

// A callback registered with an animation, which it refers to weakly.
struct UnkCapsuleListener_la787cc {
    u8 pad_0x0[0x8];
    void* context;
    void (*callback)(void* context);
    UnkRefPtr animation;  // 0x18: the animation's weak handle

    void SetCallback(void* object, void (*function)(void*)) {
        context = object;
        callback = function;
    }

    // Unregisters from the animation the listener follows now.
    void Disconnect() {
        if (UnkRefObject* handle = animation.ptr) {
            if (UnkWeakTarget* target = static_cast<WeakHandle*>(handle)->target)
                fn_710117b3f0(target, this);
            ResetRef(&animation.ptr);
        }
    }

    // Follows `target`, if there is one, in place of the animation it follows now.
    void Connect(UnkWeakTarget* target) {
        Disconnect();
        if (target) {
            UnkWeakRef* ref = reinterpret_cast<UnkWeakRef*>(&animation);
            fn_7100316018(target, ref);
            fn_710117b3e8(ref->handle ? ref->handle->target : nullptr, this);
        }
    }
};

struct UnkCapsuleActions_la787cc {
    u8 pad_0x0[0x1d8];
    base::global::CStrId first;  // 0x1d8
    u8 pad_0x1e0[0x8];
    base::global::CStrId second;  // 0x1e8
};

struct UnkCapsule_la787cc;

struct UnkCapsuleVtable_la787cc {
    void* pad_0x0[0x2b8 / 8];
    void (*vf_0x2b8)(UnkCapsule_la787cc* self, bool value);
    void* pad_0x2c0[(0x2e8 - 0x2c0) / 8];
    bool (*vf_0x2e8)(UnkCapsule_la787cc* self);
};

struct UnkCapsule_la787cc {
    UnkCapsuleVtable_la787cc* vtable;
    u8 pad_0x8[0x5a8 - 0x8];
    UnkCapsuleActorLink_la787cc first;    // 0x5a8
    UnkCapsuleActorLink_la787cc second;   // 0x5e8
    UnkCapsuleListener_la787cc listener;  // 0x628
    UnkCapsuleActions_la787cc* actions;   // 0x648
    bool used;                            // 0x650
};
static_assert(__builtin_offsetof(UnkCapsule_la787cc, used) == 0x650, "layout");

// The animation of the actor `link` leads to, or null.
static inline UnkWeakTarget* AnimationOf(UnkCapsuleActorLink_la787cc& link) {
    UnkCapsuleActor_la787cc* actor = link.Actor();
    return actor ? actor->animation : nullptr;
}

static const u64 kTrack_la787cc = 0xf4061ff25a2163d6;

void fn_7100a787cc(UnkCapsule_la787cc* self) {
    if (!self->vtable->vf_0x2e8(self) || self->used)
        return;
    self->used = true;
    if (UnkWeakTarget* animation = AnimationOf(self->first)) {
        UnkSendAction(animation, self->actions->first.data->Key(), kTrack_la787cc, 0,
                      base::global::timeline::AllLayers().bits);
        self->listener.SetCallback(self, fn_7100a78e44);
        self->listener.Connect(self->first.Actor()->animation);
        if (UnkWeakTarget* second = AnimationOf(self->second))
            UnkSendAction(second, self->actions->second.data->Key(), kTrack_la787cc, 2,
                          base::global::timeline::AllLayers().bits);
    } else {
        self->vtable->vf_0x2b8(self, true);
    }
}
