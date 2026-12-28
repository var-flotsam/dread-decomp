#pragma once

// The movement of the shots the Nailong family fires (the Nailong's thorn, the Nailugger's acid ball), as
// far as their hit tests use it: the bounce off an armed player and the word sent to the
// owner's timeline.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CFilePathStrId.h"
#include "base/global/CName.h"
#include "base/global/timeline/TLayers.h"
#include "base/reflection/UnkReflStatics.h"
#include "game/CVulkranMagmaBallMovementComponent.h"
#include "game/UnkActor.h"
#include "game/UnkTimelineCalls.h"
#include "game/UnkWeaponHitRecord.h"
#include "types.h"

extern "C" f32 atan2f(f32 y, f32 x);

struct UnkNailongShotMovement;

struct UnkNailongShotMovementVtbl {
    void* slots[0x2a8 / 8];
    void (*vf_0x2a8)(UnkNailongShotMovement* self, UnkActor* other, UnkWeaponHitInfo* info);
    void* slots_0x2b0[(0x338 - 0x2b0) / 8];
    void (*vf_0x338)(UnkNailongShotMovement* self, const f32* pos, const base::math::Vector3* angles,
                     const char* kind, base::global::CFilePathStrId* path);
};

struct UnkNailongShotMovement {
    UnkNailongShotMovementVtbl* vtbl;
    u8 pad_0x8[0x28];
    UnkActor* owner;  // 0x30
    u8 pad_0x38[0xd4];
    f32 dir_x;  // 0x10c
    f32 dir_y;  // 0x110
    f32 dir_z;  // 0x114
    u8 pad_0x118[0x118];
    UnkMagmaBallHolder* holder;  // 0x230
    u8 pad_0x238[0x170];
    void* field_0x3a8;
    UnkWeaponHitRecord hit;  // 0x3b0
    u8 pad_0x3e0[0x1f0];
    UnkMagmaBallDef* def;  // 0x5d0
    bool done;             // 0x5d8

    // Sends the shot back the way it came.
    void BounceBack(const char* kind) {
        f32 vx = dir_x;
        f32 px = owner->field_0x44;
        f32 py = owner->field_0x54;
        f32 vy = dir_y;
        f32 vz = dir_z;
        f32 pz = owner->field_0x64;
        f32 length = __builtin_sqrtf(vx * vx + vy * vy + vz * vz);
        hit.id = -1;
        f32 inv = 1.0f / (length + 0.0001f);
        hit.pos_x = px;
        hit.pos_y = py;
        hit.pos_z = pz;
        hit.dir_x = -(vx * inv);
        hit.dir_y = -(vy * inv);
        hit.dir_z = -(vz * inv);
        hit.field_0x1c = 0.0f;
        hit.field_0x20 = 0.0f;
        hit.field_0x24 = 0.0f;
        hit.extra = 0.0f;
        hit.kind = 40;
        f32 heading = atan2f(hit.dir_y, hit.dir_x);
        base::math::Vector3 angles;
        angles.x = 0.0f;
        angles.y = 0.0f;
        angles.z = heading;
        vtbl->vf_0x338(this, &hit.pos_x, &angles, kind, &g_empty_file_path_id);
    }

    // Tells the owner's timeline of the impact, on every layer.
    void SendOnImpact() {
        if (auto* timeline = static_cast<UnkTimelineComponent*>(owner->field_0x2e8)) {
            base::global::CName name("onimpact");
            base::reflection::UnkReflTypeIdArg mask;
            mask.id = base::global::timeline::AllLayers().bits;
            fn_7100a2cb7c(timeline, &name.hash, &mask.id, false, -1.0f);
        }
    }
};
static_assert(__builtin_offsetof(UnkNailongShotMovement, hit) == 0x3b0, "layout");
static_assert(__builtin_offsetof(UnkNailongShotMovement, def) == 0x5d0, "layout");
static_assert(__builtin_offsetof(UnkNailongShotMovement, done) == 0x5d8, "layout");
