// CCapsuleUsableComponent (unit 1584): the capsule is used by `user`: fades, sends both listed actors their
// actions and listens to the first one's animation, or hands the use on when there is none; then turns the
// player's input on.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkDestructors.h"
#include "base/CountedRef.h"
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "game/CAbilityGhostAura.h"
#include "game/CAnimationComponent.h"
#include "game/CInputComponent.h"
#include "game/CUsableComponent.h"
#include "game/UnkActionSend.h"
#include "game/UnkActor.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU2523.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2656.h"
#include "game/UnkTU437.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::global::CRntString;
using base::global::CStrId;

struct UnkUsable_laa1b08;
struct UnkUser_laa1b08;
void fn_7100a78db4();
extern char g_unk_717274fc28[] __attribute__((visibility("hidden")));

// What a list's owner reference points at: the actor at +0x10.
struct UnkCapsuleOwner_la782e8 : base::RefCounted {
    UnkActor* actor;
};

// A callback list whose owner is looked up on first use (state 1, then 2).
struct UnkCapsuleList_la782e8 {
    void** vtable;
    u8 source[0x28];  // 0x8: what the owner is looked up from
    u32 state;        // 0x30
    base::CountedRef owner;  // 0x38

    UnkCapsuleOwner_la782e8* Owner() {
        if (state == 1) {
            {
                base::UnkRefPtrMember found = fn_7100353be8(source);
                fn_710031d208(&owner, reinterpret_cast<base::CountedRef*>(&found));
            }
            state = 2;
        }
        return static_cast<UnkCapsuleOwner_la782e8*>(owner.ptr);
    }
};
static_assert(sizeof(UnkCapsuleList_la782e8) == 0x40, "UnkCapsuleList_la782e8 layout");

// A listener on an animation: the callback with its context, and the weak handle of what it listens to.
struct UnkCapsuleLink_la782e8 {
    void** vtable;
    void* context;
    void (*callback)();
    UnkWeakRef ref;  // 0x18

    // Stops listening to the animation the handle points at, and drops the handle.
    void Detach() {
        if (WeakHandle* h = ref.handle) {
            if (UnkWeakTarget* target = h->target)
                fn_710117b3f0(target, this);
            ResetRef(&ref.handle);
        }
    }
    // Listens to `animation` instead, or to nothing when it is null.
    void Attach(UnkWeakTarget* animation) {
        Detach();
        if (animation) {
            fn_7100316018(animation, &ref);
            fn_710117b3e8(ref.handle ? ref.handle->target : nullptr, this);
        }
    }
};

struct UnkCapsuleDef_la782e8 {
    u8 pad_0x0[0x1ac];
    f32 field_0x1ac;
    f32 field_0x1b0;
    u8 pad_0x1b4[0x1e0 - 0x1b4];
    CStrId anim_a;  // 0x1e0
    CStrId anim_b;  // 0x1e8
};

struct UnkCapsulePlayer_la782e8 {
    u8 pad_0x0[0x1d8];
    UnkInputComponent* input;  // 0x1d8
};

struct UnkCapsuleUsableComponent_la782e8 {
    u8 pad_0x0[0xe8];
    WeakHandle* user;  // 0xe8
    u8 pad_0xf0[0x578 - 0xf0];
    CRntString name;  // 0x578
    UnkCapsuleList_la782e8 list_a;  // 0x5a8
    UnkCapsuleList_la782e8 list_b;  // 0x5e8
    UnkCapsuleLink_la782e8 link;    // 0x628
    UnkCapsuleDef_la782e8* def;     // 0x648
};
static_assert(__builtin_offsetof(UnkCapsuleUsableComponent_la782e8, list_a) == 0x5a8, "layout");
static_assert(__builtin_offsetof(UnkCapsuleUsableComponent_la782e8, def) == 0x648, "layout");

static inline void* Track_la782e8(UnkCapsuleList_la782e8* list) {
    UnkCapsuleOwner_la782e8* owner = list->Owner();
    if (!owner || !owner->actor)
        return nullptr;
    return owner->actor->field_0x220;
}

bool fn_7100a782e8(UnkCapsuleUsableComponent_la782e8* self, UnkWeakTarget* user, const CRntString* name) {
    if (!user)
        return false;
    AssignRef(&self->user, fn_7100d78378(user));
    CRntString_Assign(&self->name, name);
    if (Track_la782e8(&self->list_a)) {
        {
            auto* fx = g_unk_7101d47310->field_0x1040;
            f32 delay = self->def->field_0x1ac;
            f32 duration = self->def->field_0x1b0;
            base::math::CVector3D color;
            color.x = 0.0f;
            color.y = 0.0f;
            color.z = 0.0f;
            fn_7101053c14(fx, delay, duration, &color, 1.0f);
        }
        void* track_a = self->list_a.Owner()->actor->field_0x220;
        UnkSendAction(track_a, self->def->anim_a.data->Key(), 0xf4061ff25a2163d6, 0,
                      base::global::timeline::AllLayers().bits);

        self->link.context = self;
        self->link.callback = fn_7100a78db4;
        self->link.Attach(static_cast<UnkWeakTarget*>(self->list_a.Owner()->actor->field_0x220));

        if (void* other = Track_la782e8(&self->list_b)) {
            UnkSendAction(other, self->def->anim_b.data->Key(), 0xf4061ff25a2163d6, 2,
                          base::global::timeline::AllLayers().bits);
        }
    } else {
        fn_7100aa1b08(reinterpret_cast<UnkUsable_laa1b08*>(self),
                      reinterpret_cast<UnkUser_laa1b08*>(self->user ? self->user->target : nullptr),
                      reinterpret_cast<const char* const*>(&self->name));
    }
    UnkCapsulePlayer_la782e8* player = reinterpret_cast<UnkCapsulePlayer_la782e8*>(fn_7100dec788(g_unk_7101d47310));
    if (player) {
        if (UnkInputComponent* input = player->input)
            fn_7100872460(input, true, false, g_unk_717274fc28);
    }
    return true;
}
