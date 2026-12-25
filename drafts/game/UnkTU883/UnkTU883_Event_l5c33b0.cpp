// CHydrogigaAIComponent's unit: handles an event aimed at the component. Resolves its lazily taken handle; for
// kind 0 (presentation) it sets the sub-area manager's flag and hands the named entry to fn_71005c18dc; for kind 3
// it notes the owner matches; for kind 2 it sends the player's animation the relax action after turning the player
// to face the component's owner.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/CountedRef.h"
#include "base/UnkDestructors.h"
#include "base/global/CStrId.h"
#include "base/global/StrIdInline.h"
#include "base/global/timeline/TLayers.h"
#include "game/AnimTime.h"
#include "game/CAnimationComponent.h"
#include "game/CCentralUnitAIComponent.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkCountedA5_b76.h"
#include "game/UnkGameManager.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkHydrogigaAI_b0166.h"
#include "game/UnkPlayer.h"
#include "game/UnkTU0.h"
#include "game/UnkTU1730.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2577.h"
#include "game/UnkTU2730.h"
#include "game/UnkTU437.h"
#include "game/UnkTU883.h"
#include "types.h"

using base::global::CStrId;

struct UnkActorWith_b0166;
bool fn_7101177258(UnkAnimationComponent* self, void* id, u64 variant, u64 key, const u32& flags,
                   const ActionBlendTime& time, const AnimTimeRef& start, const u32& c);

extern u64 g_unk_710164a0f0;
extern u64 g_unk_710164a0f8;

struct UnkSubAreaManager_l5c33b0 {
    u8 pad_0x0[0xae0];
    bool field_0xae0;
};

static inline UnkSubAreaManager_l5c33b0* SubAreaManager_l5c33b0() {
    void* manager = g_unk_7101d47360;
    if (!manager) {
        manager = AllocateObject(0xae8, 0x3f);
        fn_7100ee1f34(manager);
        g_unk_7101d47360 = static_cast<UnkManager*>(manager);
    }
    return static_cast<UnkSubAreaManager_l5c33b0*>(manager);
}

struct UnkHydrogigaOwner_l5c33b0 {
    u8 pad_0x0[0x44];
    f32 x;  // 0x44
};

struct UnkHydrogigaUnit_l5c33b0 {
    u8 pad_0x0[0x10];
    CStrId id;  // 0x10
};

struct UnkHydrogigaElement_l5c33b0 {
    u8 pad_0x0[0x10];
    UnkHydrogigaUnit_l5c33b0* unit;  // 0x10
    UnkActorWith_b0166* actor;       // 0x18
    u8 pad_0x20[0x10];
};

struct UnkHydrogigaEvent_l5c33b0 {
    u8 pad_0x0[0x18];
    CStrId id;  // 0x18
    u8 pad_0x20[0x130];
    UnkHydrogigaElement_l5c33b0* elements;  // 0x150
    u32 count;                              // 0x158
};

struct UnkHydrogigaPlayerObject_l5c33b0 {
    void** vtable;
    void vf_0x1e8(u32 a) { reinterpret_cast<void (*)(UnkHydrogigaPlayerObject_l5c33b0*, u32)>(vtable[0x1e8 / 8])(this, a); }
    void vf_0x1b0(const void* v) {
        reinterpret_cast<void (*)(UnkHydrogigaPlayerObject_l5c33b0*, const void*)>(vtable[0x1b0 / 8])(this, v);
    }
};

struct UnkHydrogigaPlayer_l5c33b0 {
    void** vtable;
    u8 pad_0x8[0x1e8];
    UnkHydrogigaPlayerObject_l5c33b0* field_0x1f0;
    u8 pad_0x1f8[0x28];
    UnkAnimationComponent* animation;  // 0x220
    void vf_0xd8(const void* v, u32 a) {
        reinterpret_cast<void (*)(UnkHydrogigaPlayer_l5c33b0*, const void*, u32)>(vtable[0xd8 / 8])(this, v, a);
    }
};

struct UnkVec3_l5c33b0 {
    f32 x, y, z;
};

struct UnkHydrogigaPlayerPos_l5c33b0 {
    u8 pad_0x0[0x44];
    f32 x;
};

struct UnkHydrogigaAI_l5c33b0 {
    u8 pad_0x0[0x30];
    UnkHydrogigaPlayerPos_l5c33b0* owner;  // 0x30
    u8 pad_0x38[0x149dc - 0x38];
    bool presented;  // 0x149dc
    u8 pad_0x149dd[0x14da0 - 0x149dd];
    u8 source[0x28];  // 0x14da0
    u32 state;        // 0x14dc8
    u8 pad_0x14dcc[4];
    base::CountedRef handle;  // 0x14dd0
};

struct UnkHydrogigaOwnerComponent_l5c33b0 {
    u8 pad_0x0[0x200];
    void* owner;  // 0x200
};

void fn_71005c33b0(UnkHydrogigaAI_l5c33b0* self, UnkHydrogigaEvent_l5c33b0* event, u32 kind) {
    if (self->state == 1) {
        {
            base::UnkRefPtrMember fresh = fn_7100353be8(self->source);
            fn_710031d208(&self->handle, reinterpret_cast<const base::CountedRef*>(&fresh));
        }
        self->state = 2;
    }
    auto* counted = static_cast<UnkCountedA5_b76*>(self->handle.ptr);
    void* target = static_cast<UnkHydrogigaOwnerComponent_l5c33b0*>(fn_71004067a4(counted ? counted->field_0x10 : nullptr))->owner;

    if (kind == 3 && target == event) {
        self->presented = true;
        return;
    }
    if (kind == 1 && target == event)
        return;
    if (kind == 2) {
        fn_7101199818(g_unk_7101d47330, self);
        if (target != event)
            return;
        auto* player = reinterpret_cast<UnkHydrogigaPlayer_l5c33b0*>(fn_7100dec788(g_unk_7101d47310));
        UnkVec3_l5c33b0 turn;
        UnkVec3_l5c33b0 pos;
        u64* anim_id;
        if (reinterpret_cast<UnkHydrogigaPlayerPos_l5c33b0*>(player)->x < self->owner->x) {
            turn.x = 0.0f;
            turn.y = 1.5707964f;
            turn.z = 0.0f;
            pos.x = -1117.332f;
            pos.y = 10426.61f;
            pos.z = 0.0f;
            anim_id = &g_unk_710164a0f8;
        } else {
            turn.x = 0.0f;
            turn.y = -1.5707964f;
            turn.z = 0.0f;
            pos.x = 120.055f;
            pos.y = 10426.61f;
            pos.z = 0.0f;
            anim_id = &g_unk_710164a0f0;
        }
        if (UnkHydrogigaPlayerObject_l5c33b0* object = player->field_0x1f0) {
            object->vf_0x1e8(0);
            object->vf_0x1b0(&pos);
        }
        player->vf_0xd8(&turn, 1);
        UnkAnimationComponent* animation = player->animation;
        if (self->presented) {
            u64 id = StringCrc64("relax", 5);
            u32 mode = 2;
            u32 mask = base::global::timeline::AllLayers().bits;
            fn_7101177258(animation, reinterpret_cast<void*>(id), GameManagerIdTable().field_0xd88.data->Key(),
                          0xf4061ff25a2163d6, mode, g_action_blend_time_zero, g_anim_time_ref_start, mask);
            fn_7101176a88(reinterpret_cast<UnkActorTarget*>(player->animation), true);
        } else {
            u32 mode = 2;
            u32 mask = base::global::timeline::AllLayers().bits;
            fn_7101177258(animation, reinterpret_cast<void*>(*anim_id), GameManagerIdTable().field_0xd88.data->Key(),
                          0xf4061ff25a2163d6, mode, g_action_blend_time_zero, g_anim_time_ref_start, mask);
        }
    } else if (kind == 0) {
        if (!(event->id == CStrId("0063_hydrogiga-presentation", true)))
            return;
        SubAreaManager_l5c33b0()->field_0xae0 = true;
        UnkHydrogigaElement_l5c33b0* it = event->elements;
        for (u32 i = event->count; i != 0; --i, ++it) {
            if (it->unit->id == CStrId("hydrogiga", true)) {
                fn_71005c18dc(reinterpret_cast<UnkHydrogigaAI_b0166*>(self), it->actor);
                break;
            }
        }
    }
}
