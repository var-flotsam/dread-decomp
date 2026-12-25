// CBillboardComponent's unit (tools/tu_map.py unit 1152): fits a box and a sphere around the billboards in use,
// hands the sphere to the component's entry, then plays, changes or stops the billboards' sound by how many of
// them are left, louder the nearer the player is.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/global/CFilePathStrId.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/math/CVectorOps.h"
#include "base/math/Vector3.h"
#include "base/snd/SoundHandle.h"
#include "base/snd/SoundSlot.h"
#include "game/CDizzeanSwarmControllerComponent.h"
#include "game/UnkGameManager.h"
#include "game/UnkSphere.h"
#include "game/UnkTU101.h"
#include "game/UnkTU1159.h"
#include "game/UnkTU2523.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2560.h"
#include "game/UnkVec3Result.h"
#include "game/UnkXformNode.h"
#include "game/sound/UnkSoundDesc.h"
#include "types.h"

using base::global::CFilePathStrId;
using base::global::CStrId;
using base::math::CVector2D;
using base::math::CVector3D;
using base::math::Vector3;
using base::snd::SoundHandle;

namespace base::spatial {

struct CAABox2D {
    CVector2D min;
    CVector2D max;
};

}  // namespace base::spatial

using base::spatial::CAABox2D;

struct UnkBillboardComponent_ovb0113;

f32 fn_710010d148(const base::spatial::CAABox2D* box, const CVector2D* point, CVector2D* closest);
base::snd::SoundHandle fn_7100d7c3b0(UnkEntityWithSound* self, const u32* params, bool a, bool b, bool c);
void fn_71001f3310(void* toggle, const UnkSphere* sphere);

struct UnkBillboardSettings_l728064 {
    u8 pad_0x0[0x60];
    f32 radius;  // 0x60
    u8 pad_0x64[0x130 - 0x64];
    CStrId soundName;  // 0x130
    f32 fewLeft;  // 0x138: up to this part of the billboards in use, they are few
    CFilePathStrId soundPath;  // 0x140
    f32 nearDistance;  // 0x148
    f32 farDistance;  // 0x14c
};
static_assert(__builtin_offsetof(UnkBillboardSettings_l728064, farDistance) == 0x14c, "settings layout");

struct UnkBillboardGroup_l728064 {
    u8 pad_0x0[0xb8];
    base::global::CRntVector<UnkUnit2560Element*> billboards;  // 0xb8
    u8 pad_0xe0[0x148 - 0xe0];
};
static_assert(sizeof(UnkBillboardGroup_l728064) == 0x148, "group layout");

struct UnkBillboardData_l728064 {
    u8 pad_0x0[0x18];
    u8 toggle[8];  // 0x18
};

struct UnkBillboardEntry_l728064 {
    u8 pad_0x0[0x10];
    UnkBillboardData_l728064* data;  // 0x10
};

struct UnkBillboardPlayer_l728064 {
    u8 pad_0x0[0x38];
    Transform transform;  // 0x38
};

struct UnkBillboardComponent_l728064 {
    u8 pad_0x0[0x30];
    UnkEntityWithSound* owner;  // 0x30
    u8 pad_0x38[0x8];
    UnkBillboardSettings_l728064* settings;  // 0x40
    u32 id;  // 0x48
    u8 pad_0x4c[0x4];
    UnkBillboardGroup_l728064* groups;  // 0x50
    u8 pad_0x58[0x98 - 0x58];
    SoundHandle sound;  // 0x98
    u32 lastActive;  // 0xa8
    CAABox2D box;  // 0xac
    u8 pad_0xbc[0x4];
    UnkSphere sphere;  // 0xc0
    s32 groupCount;  // 0x110
};
static_assert(__builtin_offsetof(UnkBillboardComponent_l728064, groupCount) == 0x110, "component layout");

// The sound a handle is on, null once it is gone.
static inline UnkSound* SoundOf_l728064(const SoundHandle& handle) {
    if (handle.ref && handle.ref->serial == handle.serial && handle.serial != -1)
        return handle.ref->object;
    return nullptr;
}

static inline void Reset_l728064(CAABox2D& box) {
    box.min = CVector2D{0.0f, 0.0f};
    box.max = CVector2D{0.0f, 0.0f};
}

static inline bool IsEmpty_l728064(const CAABox2D& box) {
    return box.max.x <= box.min.x || box.max.y <= box.min.y;
}

static inline void Move_l728064(CAABox2D& box, const CVector2D& by) {
    box.min.x += by.x;
    box.min.y += by.y;
    box.max.x += by.x;
    box.max.y += by.y;
}

static inline void Extend_l728064(CAABox2D& box, const CVector2D& p) {
    box.min.x = box.min.x < p.x ? box.min.x : p.x;
    box.min.y = box.min.y < p.y ? box.min.y : p.y;
    box.max.x = box.max.x > p.x ? box.max.x : p.x;
    box.max.y = box.max.y > p.y ? box.max.y : p.y;
}

static inline void SetPosition_l728064(UnkSphere& sphere, const Vector3& position) {
    fn_7100216978(&sphere, &position);
}

static inline void* Manager_l728064() {
    void* manager = g_unk_71726da048;
    if (!manager) {
        manager = AllocateObject(0xe0, 0x3f);
        fn_7100e1bca4(manager);
        g_unk_71726da048 = manager;
    }
    return manager;
}

static inline f32 Clamp_l728064(f32 v, f32 lo, f32 hi) {
    if (v <= lo)
        return lo;
    return v >= hi ? hi : v;
}

static inline void Play_l728064(UnkBillboardComponent_l728064* self, const UnkSoundDesc& desc) {
    self->sound = fn_7100d7c3b0(self->owner, reinterpret_cast<const u32*>(&desc), false, true, true);
}

static inline void Stop_l728064(UnkBillboardComponent_l728064* self, f32 fade) {
    fn_7100d7c510(reinterpret_cast<UnkShipRechargeEntity_b49a4*>(self->owner), &self->sound, fade, 0.0f);
    self->sound = g_unk_7108b6c460;
}

static inline void SetVolume_l728064(const SoundHandle& sound, f32 volume) {
    fn_7100105d34(reinterpret_cast<UnkInterp_7100105d34*>(SoundOf_l728064(sound)), volume, false, 0.2f);
}

// Whether the part in use has fallen to the limit since the last step.
static inline bool FellTo_l728064(f32 before, f32 now, f32 limit) {
    bool above = before > limit;
    return now <= limit && above;
}

// CLEANUP(steering): padding: stands in for an 8-byte static of the unit that shares the guards' block
void fn_7100728064(UnkBillboardComponent_ovb0113* component) {
    auto* self = reinterpret_cast<UnkBillboardComponent_l728064*>(component);
    auto* player = reinterpret_cast<UnkBillboardPlayer_l728064*>(fn_7100dec788(g_unk_7101d47310));
    if (!player)
        return;

    Reset_l728064(self->box);
    u32 active = 0;
    u32 total = 0;
    for (s32 i = 0; i < self->groupCount; ++i) {
        UnkBillboardGroup_l728064* group = &self->groups[i];
        for (u32 j = 0; j < group->billboards.count; ++j, ++total) {
            UnkUnit2560Element* billboard = group->billboards.data[j];
            if (billboard && fn_7100744e1c(billboard)) {
                ++active;
                CVector2D p;
                UnkVec3Result pos = GetPositionFromParentAndOffset(reinterpret_cast<UnkStruct_71007455dc*>(billboard));
                fn_710007b430(&p, reinterpret_cast<const CVector3D*>(&pos));
                if (IsEmpty_l728064(self->box))
                    Move_l728064(self->box, p);
                f32 radius = self->settings->radius;
                Extend_l728064(self->box, CVector2D{p.x + radius, p.y + radius});
                radius = self->settings->radius;
                Extend_l728064(self->box, CVector2D{p.x - radius, p.y - radius});
            }
        }
    }

    CVector2D center = (self->box.min + self->box.max) * 0.5f;
    SetPosition_l728064(self->sphere, Vector3(center.x, center.y, 0.0f));
    fn_710021693c(&self->sphere, Length(self->box.max - center));
    if (self->id != ~0u) {
        auto* entry = reinterpret_cast<UnkBillboardEntry_l728064*>(fn_7100e1caf0(Manager_l728064(), self->id));
        if (entry)
            fn_71001f3310(entry->data->toggle, &self->sphere);
    }

    if (active == 0) {
        if (SoundOf_l728064(self->sound))
            Stop_l728064(self, 0.0f);
        return;
    }

    f32 before = (f32)self->lastActive / (f32)total;
    f32 now = (f32)active / (f32)total;
    f32 fewLeft = self->settings->fewLeft;
    bool crossed = FellTo_l728064(before, now, fewLeft);
    if (!SoundOf_l728064(self->sound)) {
        if (now <= fewLeft) {
            if (self->settings->soundPath.data != &g_file_path_pool->empty) {
                static UnkSoundDesc s_few;
                s_few.kind.field_0x0 = 0;
                s_few.path = self->settings->soundPath;
                s_few.field_0x38 = 1.0f;
                s_few.field_0x44 = 1.0f;
                s_few.field_0x6c = true;
                Play_l728064(self, s_few);
            }
        } else {
            if (self->settings->soundName.data != &g_string_pool->empty) {
                static UnkSoundDesc s_many;
                s_many.kind.field_0x0 = 0;
                s_many.path = self->settings->soundPath;
                s_many.field_0x38 = 1.0f;
                s_many.field_0x44 = 1.0f;
                s_many.field_0x6c = true;
                Play_l728064(self, s_many);
            }
        }
    } else if (crossed) {
        Stop_l728064(self, 0.2f);
        if (self->settings->soundPath.data != &g_file_path_pool->empty) {
            static UnkSoundDesc s_change;
            s_change.kind.field_0x0 = 0;
            s_change.path = self->settings->soundPath;
            s_change.field_0x38 = 1.0f;
            s_change.field_0x44 = 1.0f;
            s_change.field_0x6c = true;
            s_change.field_0x4c = 0.2f;
            Play_l728064(self, s_change);
        }
    }

    if (SoundOf_l728064(self->sound)) {
        CVector2D closest = {0.0f, 0.0f};
        Vector3 playerPosition = player->transform.GetTranslation();
        CVector2D point;
        fn_710007b430(&point, reinterpret_cast<const CVector3D*>(&playerPosition));
        f32 distance = fn_710010d148(&self->box, &point, &closest);
        UnkBillboardSettings_l728064* settings = self->settings;
        if (distance < settings->nearDistance) {
            SetVolume_l728064(self->sound, 1.0f);
        } else {
            f32 range = settings->farDistance - settings->nearDistance;
            SetVolume_l728064(self->sound, 1.0f - Clamp_l728064(distance - settings->nearDistance, 0.0f, range) / range);
        }
    }
    self->lastActive = active;
}

namespace {
alignas(8) char unk_statics_0[8];
char unk_statics_anchor;
}  // namespace
// CLEANUP(steering): padding: stands in for an 8-byte static of the unit that shares the guards' block
void refl_UnkStaticsUse_7100728064(void** out) {
    out[0] = unk_statics_0;
    out[1] = &unk_statics_anchor;
}
