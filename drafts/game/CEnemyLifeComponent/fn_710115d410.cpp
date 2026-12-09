// CEnemyLifeComponent unit (tools/tu_map.py unit 2714): fn_710115d410 plays an enemy's death effects: a model
// effect turned along the hit's direction, an effect on the owner's FX component, then (unless frozen or the AI
// takes over) the death timeline ids. Names and layouts are placeholders.
#include "../../../src/game_s2/UnkSpitSend.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "game/CAutclastChargeAttack.h"
#include "game/CFXComponent.h"
#include "game/CFrozenComponent.h"
#include "game/UnkModelManager.h"
#include "game/UnkSwitchObject.h"
#include "game/UnkTU134.h"
#include "game/UnkTU2739.h"
#include "game/UnkTU54.h"
#include "game/UnkTimelineCalls.h"
#include "game/UnkTimelineComponent.h"
#include "game/UnkXformNode.h"
#include "types.h"

using base::global::CFilePathStrId;
using base::global::CStrId;

char* fn_7101157768(char* p0);

extern CFilePathStrId g_unk_7172a09c38 __attribute__((visibility("hidden")));  // the default death effect
extern CFilePathStrId g_unk_7172a09c40 __attribute__((visibility("hidden")));  // the kind-2 owner effect
extern const u64 g_unk_710164d030;  // the fallback death timeline id (reached through the GOT)

// The effect object the model manager hands out.
struct UnkDeathFxVtable_l15d410 {
    void* unk_0x0[2];
    void (*set_position)(UnkFxObject_ovb0041* self, const base::math::Vector3* v);  // 0x10
    void (*set_rotation)(UnkFxObject_ovb0041* self, const base::math::Vector3* v);  // 0x18
    void (*set_scale)(UnkFxObject_ovb0041* self, const base::math::Vector3* v);     // 0x20
    void* unk_0x28[13];
    void (*set_loop)(UnkFxObject_ovb0041* self, bool loop);  // 0x90
    void (*set_speed)(UnkFxObject_ovb0041* self, f32 speed);  // 0x98
};

static inline UnkDeathFxVtable_l15d410* Vtable_l15d410(UnkFxObject_ovb0041* fx) {
    return *reinterpret_cast<UnkDeathFxVtable_l15d410**>(fx);
}

struct UnkDeathAi_l15d410;
struct UnkDeathAiVtable_l15d410 {
    void* unk_0x0[0xa5];
    bool (*handles_death)(UnkDeathAi_l15d410* self, f32 delay);  // 0x528
};
struct UnkDeathAi_l15d410 {
    UnkDeathAiVtable_l15d410* vt;
};

struct UnkDeathOwner_l15d410 {
    u8 pad_0x0[0x240];
    UnkDeathAi_l15d410* ai;  // 0x240
    u8 pad_0x248[0x38];
    void* fx;  // 0x280
    u8 pad_0x288[0x40];
    void* frozen;  // 0x2c8
    u8 pad_0x2d0[0x18];
    UnkTimelineComponent* timeline;  // 0x2e8
};

struct UnkDeathData_l15d410 {
    u8 pad_0x0[0x11c];
    f32 delay;      // 0x11c
    CStrId death;   // 0x120
    CStrId death_b;  // 0x128
};

struct UnkEnemyLife_l15d410 {
    u8 pad_0x0[0x30];
    UnkDeathOwner_l15d410* owner;  // 0x30
    u8 pad_0x38[0x228];
    UnkDeathData_l15d410* data;  // 0x260
};

struct UnkDeathInfo_l15d410 {
    u8 pad_0x0[0x6c];
    base::math::Vector3 position;   // 0x6c
    base::math::Vector3 direction;  // 0x78
    u8 pad_0x84[0x2c];
    s32 kind;  // 0xb0
};
static_assert(__builtin_offsetof(UnkDeathInfo_l15d410, kind) == 0xb0, "layout");

static inline UnkModelManager* ModelManager_l15d410() {
    if (!g_unk_71726b0cd8) {
        UnkModelManager* m = static_cast<UnkModelManager*>(AllocateObject(0x1e8, 0x3f));
        fn_71011a870c(m);
        g_unk_71726b0cd8 = m;
    }
    return g_unk_71726b0cd8;
}

static inline bool HasPath(const CFilePathStrId* path) {
    return path->data != &g_file_path_pool->empty;
}

static inline bool HasTimeline(UnkTimelineComponent* timeline, const CStrId& id) {
    u64 key = id.data->Key();
    return fn_7100a2c13c(timeline, &key);
}

static inline void PlayTimeline(UnkTimelineComponent* timeline, const CStrId& id) {
    u64 key = id.data->Key();
    u32 value = base::global::timeline::AllLayers().bits;
    fn_7100a2cb7c(timeline, &key, &value, false, -1.0f);
}

static inline void PlayTimeline(UnkTimelineComponent* timeline, const u64* id) {
    u32 value = base::global::timeline::AllLayers().bits;
    fn_7100a2cb7c(timeline, id, &value, false, -1.0f);
}

// Plays the fallback id when the timeline has it.
static inline bool PlayFallback(UnkEnemyLife_l15d410* self, const u64* id) {
    UnkTimelineComponent* timeline = self->owner->timeline;
    if (!timeline || !fn_7100a2c13c(timeline, id))
        return false;
    PlayTimeline(self->owner->timeline, id);
    return true;
}

void fn_710115d410(UnkEnemyLife_l15d410* self, UnkDeathInfo_l15d410* info) {
    if (!self->owner->fx)
        return;

    // At function scope: none of their stack slots is shared, as in the original.
    base::math::Vector3 position;
    base::math::Vector3 angles;
    base::math::Vector3 scale;
    base::math::CVector3D offset;
    base::math::CVector3D rotation;

    const CFilePathStrId* path = &CFilePathStrId::Empty();
    if (info->kind == 3) {
        path = reinterpret_cast<const CFilePathStrId*>(fn_7101157768(static_cast<char*>(self->owner->fx)));
        if (!HasPath(path))
            path = &g_unk_7172a09c38;
    }
    if (HasPath(path)) {
        const base::math::Vector3& direction = info->direction;
        base::math::Vector3 turn = fn_710007a7f0(base::math::Vector3(direction.x, -direction.y, direction.z));
        UnkModelManager* manager = ModelManager_l15d410();
        position = info->position;
        angles = turn;
        scale = base::math::Vector3(1.0f, 1.0f, 1.0f);
        UnkFxObject_ovb0041* fx = fn_71003b7db0(manager, path, false, true);
        if (fx) {
            Vtable_l15d410(fx)->set_position(fx, &position);
            Vtable_l15d410(fx)->set_rotation(fx, &angles);
            Vtable_l15d410(fx)->set_scale(fx, &scale);
            fn_7100146dac(reinterpret_cast<UnkSwitchObject*>(fx), true);
            Vtable_l15d410(fx)->set_loop(fx, false);
            Vtable_l15d410(fx)->set_speed(fx, 1.0f);
            fn_71011a9bb4(manager, fx);
        }
    }

    const CFilePathStrId* owner_path = info->kind == 2 ? &g_unk_7172a09c40 : &CFilePathStrId::Empty();
    if (HasPath(owner_path)) {
        char* effect = fn_71011520a8(static_cast<char*>(self->owner->fx), 1,
                                     reinterpret_cast<char*>(const_cast<CFilePathStrId*>(owner_path)), 1);
        if (effect) {
            offset.x = 0.0f;
            offset.y = 0.0f;
            offset.z = 0.0f;
            rotation.x = 0.0f;
            rotation.y = 0.0f;
            rotation.z = 0.0f;
            fn_710115217c(self->owner->fx, effect, 0, 5, &CStrId::Empty(), offset, rotation, nullptr);
            CFXComponent_AddNamedEffect(static_cast<UnkRinkaControl_ovb0090*>(self->owner->fx),
                          reinterpret_cast<UnkFxObject_ovb0041*>(effect),
                          reinterpret_cast<UnkRinkaEntry_ruc**>(&CStrId::Empty()), nullptr, 0);
        }
    }

    if (void* frozen = self->owner->frozen) {
        if (fn_71007f9f20(frozen))
            return;
    }

    UnkDeathAi_l15d410* ai = self->owner->ai;
    if (!ai || !ai->vt->handles_death(ai, self->data->delay)) {
        // An unset death id falls back to the common one.
        if (self->data->death.data->Key() != ~0ull || !PlayFallback(self, &g_unk_710164d030)) {
            if (UnkTimelineComponent* timeline = self->owner->timeline) {
                if (HasTimeline(timeline, self->data->death))
                    PlayTimeline(self->owner->timeline, self->data->death);
            }
        }
    }

    if (self->data->death_b.data->Key() != ~0ull) {
        if (HasTimeline(self->owner->timeline, self->data->death_b))
            PlayTimeline(self->owner->timeline, self->data->death_b);
    }
}
