// CHydrogigaAIComponent's unit: starts the grab camera, pointing it from the target actor at the owner and
// taking its preset from the owner's character class, then switches the camera holder to it.
// Names and layouts are placeholders.
#include "base/global/CStrId.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CCameraComponent.h"
#include "game/UnkActor.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkCameraCtrl.h"
#include "game/UnkGameManager.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkWeakRefAt.h"
#include "types.h"

using base::global::CStrId;

const base::reflection::CClass* fn_7100d233f8();  // CCharClassOverrideMeleeCameraFXPresetTrack::refl_GetClass

// The default preset and the default second id of the grab camera.
extern __attribute__((visibility("hidden"))) CStrId g_unk_71726eb478;
extern __attribute__((visibility("hidden"))) CStrId g_unk_71726eb480;

// Declared with this type in src/game/UnkTU883/UnkTU883_DropCameras_l5c0a3c.cpp.
struct UnkHydrogigaCameras_l5c0a3c;
void fn_71005c0a3c(UnkHydrogigaCameras_l5c0a3c* self);

void fn_710086f0e0(UnkWeakRefAt<0x200>* self, UnkWeakTarget* other);

// The id table's slot at +0x1380 (UnkGameManagerIdTable does not name it yet).
struct UnkIdTableSlot1380_l5c06fc {
    u8 pad_0x0[0x1380];
    CStrId field_0x1380;
};

// The preset track found in the character class.
struct UnkPresetTrack_l5c06fc {
    u8 pad_0x0[0x18];
    CStrId preset;
};

struct UnkGrabCamera_l5c06fc {
    UnkCameraCtrl base;
    u8 pad_0x28[0x1d8 - 0x28];
    CStrId preset;  // 0x1d8
    f32 dir_x;      // 0x1e0
    f32 dir_y;
    f32 dir_z;
    f32 field_0x1ec;
    f32 field_0x1f0;
    u8 pad_0x1f4[4];
    CStrId field_0x1f8;
};
static_assert(__builtin_offsetof(UnkGrabCamera_l5c06fc, field_0x1f8) == 0x1f8, "layout");

struct UnkHydrogigaAI_l5c06fc {
    u8 pad_0x0[0x30];
    UnkActor* owner;
};

struct UnkVec_l5c06fc {
    f32 x, y, z;
};

static inline UnkVec_l5c06fc operator-(const UnkVec_l5c06fc& a, const UnkVec_l5c06fc& b) {
    return {a.x - b.x, a.y - b.y, a.z - b.z};
}

static inline UnkVec_l5c06fc operator*(const UnkVec_l5c06fc& v, f32 s) {
    return {v.x * s, v.y * s, v.z * s};
}

static inline UnkVec_l5c06fc Normalized(const UnkVec_l5c06fc& v) {
    return v * (1.0f / (__builtin_sqrtf(v.x * v.x + v.y * v.y + v.z * v.z) + 0.0001f));
}

static inline UnkVec_l5c06fc Pos(const UnkActor* actor) {
    return {actor->field_0x44, actor->field_0x54, actor->field_0x64};
}

static inline CStrId& GrabCameraId() {
    return reinterpret_cast<UnkIdTableSlot1380_l5c06fc&>(GameManagerIdTable()).field_0x1380;
}

bool fn_71005c06fc(UnkHydrogigaAI_l5c06fc* self) {
    void* holder = fn_7100defcec(g_unk_7101d47310);
    if (!holder)
        return true;
    if (UnkCameraCtrl* current = fn_71010e2080(holder)) {
        if (fn_710009d50c(current->vf_0x0(), fn_710086e570()))
            fn_71005c0a3c(static_cast<UnkHydrogigaCameras_l5c0a3c*>(holder));
    }
    UnkCameraCtrl* ctrl = fn_71010e389c(holder, &GrabCameraId());
    if (!ctrl || ctrl->vf_0x0() != fn_710086e570())
        return true;
    auto* camera = reinterpret_cast<UnkGrabCamera_l5c06fc*>(ctrl);

    fn_710086f0e0(reinterpret_cast<UnkWeakRefAt<0x200>*>(camera), reinterpret_cast<UnkWeakTarget*>(self->owner));
    UnkActor* target = fn_7100d7c990(self->owner);
    UnkVec_l5c06fc dir = Normalized(Pos(self->owner) - Pos(target));

    UnkTrackQuery query = {fn_7100d233f8(), nullptr, -1.0f};
    UnkPresetTrack_l5c06fc* track = nullptr;
    if (void* animation = self->owner->field_0x220) {
        fn_710117b08c(static_cast<UnkAnimationComponent*>(animation), &query);
        track = reinterpret_cast<UnkPresetTrack_l5c06fc*>(query.result);
    }
    if (track)
        camera->preset = track->preset;
    else
        camera->preset = g_unk_71726eb478;
    camera->dir_x = dir.x;
    camera->dir_y = dir.y;
    camera->dir_z = dir.z;
    camera->field_0x1ec = 0.33f;
    camera->field_0x1f0 = 0.01f;
    camera->field_0x1f8 = g_unk_71726eb480;

    fn_71010e4168(holder, &GrabCameraId(), false);
    return true;
}
