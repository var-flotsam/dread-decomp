// CBeamBoxComponent's unit (1355): the box is done. Every linked actor plays its entry's action (from the start,
// or at its end when `animate` is off) and gets its entry's id; then, in a scenario, the owner's two colliders
// take a new mask and the box is marked done and listed; the owner gets its own id last.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/CountedRef.h"
#include "base/global/CStrId.h"
#include "base/reflection/UnkReflStatics.h"
#include "game/CBeamBoxComponent.h"
#include "game/CCollisionComponent.h"
#include "game/CItemLifeComponent.h"
#include "game/CNavMeshItemComponent.h"
#include "game/CPullableGrapplePointComponent.h"
#include "game/UnkActionSend.h"
#include "game/UnkCallbackSet_7101a33fa0.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU1730.h"
#include "game/UnkTU372.h"
#include "game/UnkTU437.h"
#include "types.h"

using base::global::CStrId;

struct UnkWeakTarget;
struct UnkBeamBox_l8a733c;

// The component of an actor that takes its state from the end of an action, or null.
struct UnkRefl_fn_71008a86a8;
template <>
base::reflection::ReflectedObject* base::reflection::refl_FindTyped<UnkRefl_fn_71008a86a8>(void*);

// The names of the owner's two colliders.
__attribute__((visibility("hidden"))) extern const CStrId g_unk_717272eb68[2];

struct UnkBeamAnimation_l8a6d40 {
    u8 pad_0x0[0x2c8];
    u32 field_0x2c8;
};

struct UnkBeamActor_l8a6d40 {
    u8 pad_0x0[0x220];
    UnkBeamAnimation_l8a6d40* animation;  // 0x220
    u8 pad_0x228[0x2a0 - 0x228];
    void* collision;  // 0x2a0
};

struct UnkBeamLinkHandle_l8a6d40 : base::RefCounted {
    UnkBeamActor_l8a6d40* actor;  // 0x10
};

// A linked actor, and the id its action and its navigation item go by.
struct UnkBeamEntry_l8a6d40 {
    UnkCallbackSet_7101a33fa0 link;
    CStrId id;  // 0x40

    // The linked actor, or null; the link is resolved once (while its state is 1).
    UnkBeamActor_l8a6d40* Actor() {
        if (link.field_0x30 == 1) {
            {
                base::UnkRefPtrMember fresh = fn_7100353be8(&link.callbacks);
                fn_710031d208(&link.owner, reinterpret_cast<const base::CountedRef*>(&fresh));
            }
            link.field_0x30 = 2;
        }
        auto* handle = static_cast<UnkBeamLinkHandle_l8a6d40*>(link.owner.ptr);
        return handle ? handle->actor : nullptr;
    }
};
static_assert(sizeof(UnkBeamEntry_l8a6d40) == 0x48, "");

struct UnkBeamEntries_l8a6d40 {
    UnkBeamEntry_l8a6d40* data;
    u32 count;
};

struct UnkBeamBox_l8a6d40 {
    u8 pad_0x0[0x30];
    UnkBeamActor_l8a6d40* owner;  // 0x30
    u8 pad_0x38[0x388 - 0x38];
    UnkBeamEntries_l8a6d40 entries;  // 0x388
    u8 pad_0x398[0x438 - 0x398];
    bool done;  // 0x438

    const UnkBeamEntry_l8a6d40& EntryAt(u32 index) {
        return *reinterpret_cast<UnkBeamEntry_l8a6d40*>(fn_71008a84e4(&entries, index));
    }
};
static_assert(__builtin_offsetof(UnkBeamBox_l8a6d40, done) == 0x438, "");

static inline void* NavMeshItem(UnkBeamActor_l8a6d40* actor) {
    return fn_71002b3b84(reinterpret_cast<UnkWeakTarget*>(actor));
}

static inline void SetColliderMask(void* collision, const CStrId& name, u32 mask) {
    fn_7100863730(collision, &name, &mask);
}

void fn_71008a6d40(UnkBeamBox_l8a733c* box, bool animate) {
    UnkBeamBox_l8a6d40* self = reinterpret_cast<UnkBeamBox_l8a6d40*>(box);
    for (u32 i = 0; i < self->entries.count; ++i) {
        UnkBeamEntry_l8a6d40 entry(self->EntryAt(i));
        if (UnkBeamAnimation_l8a6d40* animation = entry.Actor()->animation) {
            if (animate) {
                UnkSendAction(animation, entry.id.data->Key(), 0xf4061ff25a2163d6, 0,
                              base::global::timeline::AllLayers().bits);
            } else {
                if (base::reflection::refl_FindTyped<UnkRefl_fn_71008a86a8>(entry.Actor()))
                    animation->field_0x2c8 = 1;
                UnkSendAction(animation, entry.id.data->Key(), 0xf4061ff25a2163d6, 0, g_action_blend_time_default,
                              g_anim_time_ref_end, base::global::timeline::AllLayers().bits);
            }
        }
        if (void* item = NavMeshItem(entry.Actor()))
            fn_71009c0f1c(item, entry.id.data->Key());
    }

    if (g_unk_7101d47310->field_0x608) {
        if (void* collision = self->owner->collision) {
            SetColliderMask(collision, g_unk_717272eb68[1], 0x200000);
            SetColliderMask(collision, g_unk_717272eb68[0], 0x200000);
        }
        self->done = true;
        fn_710082d0ac(reinterpret_cast<UnkPickList_ovb0094*>(&g_unk_7172732378), self);
    }
    if (void* item = NavMeshItem(self->owner)) {
        fn_71009c0f1c(item, 0xb15b31b835c17820);
        fn_71009c0974(item, true);
    }
}
