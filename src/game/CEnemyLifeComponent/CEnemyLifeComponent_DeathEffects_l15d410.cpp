// CEnemyLifeComponent unit (2714): fn_710115d410 plays an enemy's death effects (a model effect turned along the
// hit, an effect on the owner's FX component, then the death timeline ids).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/global/timeline/TLayers.h"
#include "base/math/CVector.h"
#include "game/CAutclastChargeAttack.h"
#include "game/CFXComponent.h"
#include "game/CFrozenComponent.h"
#include "game/UnkActor.h"
#include "game/UnkModelManager.h"
#include "game/UnkSwitchObject.h"
#include "game/UnkTU134.h"
#include "game/UnkTU2739.h"
#include "game/UnkTU54.h"
#include "game/UnkTimelineCalls.h"
#include "game/UnkTimelineComponent.h"
#include "types.h"

using base::global::CFilePathStrId;
using base::global::CStrId;

char* fn_7101157768(char* p0);

extern CFilePathStrId g_unk_7172a09c38 __attribute__((visibility("hidden")));  // the default death effect
extern CFilePathStrId g_unk_7172a09c40 __attribute__((visibility("hidden")));  // the kind-2 owner effect
extern const u64 g_unk_710164d030;  // the fallback death timeline id (reached through the GOT)

// The effect object the model manager hands out.
struct UnkDeathFx_l15d410 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void SetPosition(const base::math::Vector3* v);
    virtual void SetRotation(const base::math::Vector3* v);
    virtual void SetScale(const base::math::Vector3* v);
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual void vf_0x38();
    virtual void vf_0x40();
    virtual void vf_0x48();
    virtual void vf_0x50();
    virtual void vf_0x58();
    virtual void vf_0x60();
    virtual void vf_0x68();
    virtual void vf_0x70();
    virtual void vf_0x78();
    virtual void vf_0x80();
    virtual void vf_0x88();
    virtual void SetLoop(bool loop);
    virtual void SetSpeed(f32 speed);
};

struct UnkDeathAi_l15d410;
struct UnkDeathAiVtable_l15d410 {
    void* unk_0x0[0xa5];
    bool (*handles_death)(UnkDeathAi_l15d410* self, f32 delay);  // 0x528
};

struct UnkDeathAi_l15d410 {
    UnkDeathAiVtable_l15d410* vtable;

    // True when the AI plays the death itself.
    bool HandlesDeath(f32 delay) { return vtable->handles_death(this, delay); }
};

struct UnkDeathData_l15d410 {
    u8 pad_0x0[0x11c];
    f32 delay;       // 0x11c
    CStrId death;    // 0x120
    CStrId death_b;  // 0x128
};

struct UnkEnemyLife_l15d410 {
    u8 pad_0x0[0x30];
    UnkActor* owner;  // 0x30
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

static inline base::math::Vector3 FlipY(const base::math::Vector3& v) {
    base::math::Vector3 flipped = v;
    flipped.y = -flipped.y;
    return flipped;
}

// The angles that turn an effect along a hit's direction.
static inline base::math::Vector3 HitAngles(const base::math::Vector3& direction) {
    return fn_710007a7f0(FlipY(direction));
}

static inline void SpawnEffect(UnkModelManager* manager, const CFilePathStrId* path, base::math::Vector3 position,
                               base::math::Vector3 angles, base::math::Vector3 scale) {
    UnkFxObject_ovb0041* object = fn_71003b7db0(manager, path, false, true);
    if (object) {
        UnkDeathFx_l15d410* fx = reinterpret_cast<UnkDeathFx_l15d410*>(object);
        fx->SetPosition(&position);
        fx->SetRotation(&angles);
        fx->SetScale(&scale);
        fn_7100146dac(reinterpret_cast<UnkSwitchObject*>(object), true);
        fx->SetLoop(false);
        fx->SetSpeed(1.0f);
        fn_71011a9bb4(manager, object);
    }
}

static inline void PlaceEffect(void* component, char* effect, base::math::Vector3 offset,
                               base::math::Vector3 rotation) {
    fn_710115217c(component, effect, 0, 5, &CStrId::Empty(), reinterpret_cast<const base::math::CVector3D&>(offset),
                  reinterpret_cast<const base::math::CVector3D&>(rotation), nullptr);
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

void fn_710115d410(UnkEnemyLife_l15d410* self, UnkDeathInfo_l15d410* info) {
    if (!self->owner->field_0x280)
        return;

    const CFilePathStrId* path = &CFilePathStrId::Empty();
    if (info->kind == 3) {
        path = reinterpret_cast<const CFilePathStrId*>(fn_7101157768(static_cast<char*>(self->owner->field_0x280)));
        if (path->data == &g_file_path_pool->empty)
            path = &g_unk_7172a09c38;
    }
    if (path->data != &g_file_path_pool->empty) {
        base::math::Vector3 turn = HitAngles(info->direction);
        UnkModelManager* manager = ModelManager_l15d410();
        SpawnEffect(manager, path, info->position, turn, base::math::Vector3(1.0f, 1.0f, 1.0f));
    }

    const CFilePathStrId* owner_path = info->kind == 2 ? &g_unk_7172a09c40 : &CFilePathStrId::Empty();
    if (owner_path->data != &g_file_path_pool->empty) {
        char* effect = fn_71011520a8(static_cast<char*>(self->owner->field_0x280), 1,
                                     reinterpret_cast<char*>(const_cast<CFilePathStrId*>(owner_path)), 1);
        if (effect) {
            PlaceEffect(self->owner->field_0x280, effect, base::math::Vector3(0.0f, 0.0f, 0.0f),
                        base::math::Vector3(0.0f, 0.0f, 0.0f));
            CFXComponent_AddNamedEffect(static_cast<UnkRinkaControl_ovb0090*>(self->owner->field_0x280),
                                        reinterpret_cast<UnkFxObject_ovb0041*>(effect),
                                        reinterpret_cast<UnkRinkaEntry_ruc**>(&CStrId::Empty()), nullptr, 0);
        }
    }

    if (void* frozen = self->owner->field_0x2c8) {
        if (fn_71007f9f20(frozen))
            return;
    }

    UnkDeathAi_l15d410* ai = static_cast<UnkDeathAi_l15d410*>(self->owner->field_0x240);
    if (!ai || !ai->HandlesDeath(self->data->delay)) {
        // An unset death id falls back to the common one, when the timeline has it.
        UnkTimelineComponent* timeline = nullptr;
        bool fallback = false;
        if (self->data->death.data->Key() == ~0ull) {
            timeline = static_cast<UnkTimelineComponent*>(self->owner->field_0x2e8);
            if (timeline) {
                fallback = fn_7100a2c13c(timeline, &g_unk_710164d030);
                timeline = static_cast<UnkTimelineComponent*>(self->owner->field_0x2e8);
            }
        }
        if (!fallback) {
            if (UnkTimelineComponent* own = static_cast<UnkTimelineComponent*>(self->owner->field_0x2e8)) {
                if (HasTimeline(own, self->data->death))
                    PlayTimeline(static_cast<UnkTimelineComponent*>(self->owner->field_0x2e8), self->data->death);
            }
        } else {
            PlayTimeline(timeline, &g_unk_710164d030);
        }
    }

    if (self->data->death_b.data->Key() != ~0ull) {
        if (HasTimeline(static_cast<UnkTimelineComponent*>(self->owner->field_0x2e8), self->data->death_b))
            PlayTimeline(static_cast<UnkTimelineComponent*>(self->owner->field_0x2e8), self->data->death_b);
    }
}
