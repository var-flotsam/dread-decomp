// CHydrogigaAIComponent's unit: handles an animation event aimed at the component: the presentation's entry,
// the intro flag, and turning the player to face the boss. Names and layouts are placeholders.
#include "base/CountedRef.h"
#include "base/UnkDestructors.h"
#include "base/global/CStrId.h"
#include "base/global/StrIdInline.h"
#include "base/global/timeline/TLayers.h"
#include "base/math/CVector.h"
#include "game/AnimTime.h"
#include "game/CAnimationComponent.h"
#include "game/CCentralUnitAIComponent.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkCountedA5_b76.h"
#include "game/UnkFlags_7101176ea8.h"
#include "game/UnkGameManager.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkTU0.h"
#include "game/UnkTU1730.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2577.h"
#include "game/UnkTU2730.h"
#include "game/UnkTU437.h"
#include "types.h"

using base::global::CStrId;
using base::math::CVector3D;

bool fn_7101177258(UnkAnimationComponent* self, void* id, u64 variant, u64 key, const u32& flags, const ActionBlendTime& time,
                   const AnimTimeRef& start, const u32& c);

extern u64 g_unk_710164a0f0;
extern u64 g_unk_710164a0f8;

struct UnkPlayerBody_l5c33b0 {
    void** vtable;

    void vf_0x1e8(u32 a) {
        reinterpret_cast<void (*)(UnkPlayerBody_l5c33b0*, u32)>(vtable[0x1e8 / 8])(this, a);
    }
    void vf_0x1b0(const CVector3D& position) {
        reinterpret_cast<void (*)(UnkPlayerBody_l5c33b0*, const CVector3D&)>(vtable[0x1b0 / 8])(this, position);
    }
};

struct UnkPlayer_l5c33b0 {
    void** vtable;
    u8 pad_0x8[0x3c];
    f32 x;  // 0x44
    u8 pad_0x48[0x1f0 - 0x48];
    UnkPlayerBody_l5c33b0* body;  // 0x1f0
    u8 pad_0x1f8[0x28];
    UnkAnimationComponent* animation;  // 0x220

    void vf_0xd8(const CVector3D& angles, bool flag) {
        reinterpret_cast<void (*)(UnkPlayer_l5c33b0*, const CVector3D&, bool)>(vtable[0xd8 / 8])(this, angles, flag);
    }
};

struct UnkOwner_l5c33b0 {
    u8 pad_0x0[0x44];
    f32 x;  // 0x44
};

struct UnkHydrogiga_l5c33b0 {
    u8 pad_0x0[0x30];
    UnkOwner_l5c33b0* owner;  // 0x30
    u8 pad_0x38[0x149dc - 0x38];
    bool presented;  // 0x149dc
    u8 pad_0x149dd[0x14da0 - 0x149dd];
    u8 source[0x28];  // 0x14da0
    u32 state;        // 0x14dc8
    u8 pad_0x14dcc[4];
    base::CountedRef handle;  // 0x14dd0
};

struct UnkEntryUnit_l5c33b0 {
    u8 pad_0x0[0x10];
    CStrId id;  // 0x10
};

struct UnkEntry_l5c33b0 {
    u8 pad_0x0[0x10];
    UnkEntryUnit_l5c33b0* unit;  // 0x10
    void* actor;                 // 0x18
    u8 pad_0x20[0x10];
};

struct UnkEventSource_l5c33b0 {
    u8 pad_0x0[0x18];
    CStrId id;  // 0x18
    u8 pad_0x20[0x130];
    UnkEntry_l5c33b0* entries;  // 0x150
    u32 count;                  // 0x158
};

struct UnkAiOwner_l5c33b0 {
    u8 pad_0x0[0x200];
    UnkEventSource_l5c33b0* source;  // 0x200
};

struct UnkSubAreaManager_l5c33b0 {
    u8 pad_0x0[0xae0];
    bool field_0xae0;
};

// Declared with these types in src/game/UnkTU883/UnkTU883_Hydrogiga_ovb0166.cpp.
struct UnkHydrogigaAI_b0166;
struct UnkActorWith_b0166;
void fn_71005c18dc(UnkHydrogigaAI_b0166* self, UnkActorWith_b0166* actor);

static inline UnkSubAreaManager_l5c33b0* SubAreaManager_l5c33b0() {
    void* manager = g_unk_7101d47360;
    if (!manager) {
        manager = AllocateObject(0xae8, 0x3f);
        fn_7100ee1f34(manager);
        g_unk_7101d47360 = static_cast<UnkManager*>(manager);
    }
    return static_cast<UnkSubAreaManager_l5c33b0*>(manager);
}

static inline bool SendAction_l5c33b0(UnkAnimationComponent* animation, u64 id, u64 variant, UnkFlags_7101176ea8 flags,
                                      UnkFlags_7101176ea8 layers) {
    return fn_7101177258(animation, reinterpret_cast<void*>(id), variant, 0xf4061ff25a2163d6, flags.value,
                         g_action_blend_time_zero, g_anim_time_ref_start, layers.value);
}

void fn_71005c33b0(UnkHydrogiga_l5c33b0* self, UnkEventSource_l5c33b0* event, u32 kind) {
    if (self->state == 1) {
        {
            base::UnkRefPtrMember fresh = fn_7100353be8(self->source);
            fn_710031d208(&self->handle, reinterpret_cast<const base::CountedRef*>(&fresh));
        }
        self->state = 2;
    }
    auto* counted = static_cast<UnkCountedA5_b76*>(self->handle.ptr);
    UnkEventSource_l5c33b0* source =
        static_cast<UnkAiOwner_l5c33b0*>(fn_71004067a4(counted ? counted->field_0x10 : nullptr))->source;

    if (kind == 3 && source == event) {
        self->presented = true;
        return;
    }
    if (kind == 1 && source == event)
        return;

    switch (kind) {
    case 2: {
        fn_7101199818(g_unk_7101d47330, self);
        if (source != event)
            return;
        auto* player = reinterpret_cast<UnkPlayer_l5c33b0*>(fn_7100dec788(g_unk_7101d47310));
        const bool left = player->x < self->owner->x;
        CVector3D angles;
        angles.x = 0.0f;
        angles.y = -1.5707964f;
        angles.z = 0.0f;
        CVector3D position;
        position.x = 120.055f;
        position.y = 10426.61f;
        position.z = 0.0f;
        u64* action;
        if (left) {
            angles.x = 0.0f;
            angles.y = 1.5707964f;
            angles.z = 0.0f;
            position.x = -1117.332f;
            position.y = 10426.61f;
            position.z = 0.0f;
            action = &g_unk_710164a0f8;
        } else {
            action = &g_unk_710164a0f0;
        }
        if (UnkPlayerBody_l5c33b0* body = player->body) {
            body->vf_0x1e8(0);
            body->vf_0x1b0(position);
        }
        player->vf_0xd8(angles, true);
        if (!self->presented) {
            SendAction_l5c33b0(player->animation, *action, GameManagerIdTable().field_0xd88.data->Key(), 2,
                               base::global::timeline::AllLayers().bits);
        } else {
            SendAction_l5c33b0(player->animation, StringCrc64("relax", 5), GameManagerIdTable().field_0xd88.data->Key(), 2,
                               base::global::timeline::AllLayers().bits);
            fn_7101176a88(reinterpret_cast<UnkActorTarget*>(player->animation), true);
        }
        break;
    }
    case 0: {
        if (!(event->id == CStrId("0063_hydrogiga-presentation", true)))
            return;
        SubAreaManager_l5c33b0()->field_0xae0 = true;
        for (UnkEntry_l5c33b0 *it = event->entries, *end = it + event->count; it != end; ++it) {
            if (it->unit->id == CStrId("hydrogiga", true)) {
                fn_71005c18dc(reinterpret_cast<UnkHydrogigaAI_b0166*>(self),
                              static_cast<UnkActorWith_b0166*>(it->actor));
                break;
            }
        }
        break;
    }
    }
}
