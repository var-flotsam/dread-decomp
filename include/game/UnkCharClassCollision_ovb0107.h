#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntSmallDictionary.h"
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/reflection/ReflectedClass.h"
#include "reflected/game/logic/collision/EColMat.h"
#include "types.h"

struct UnkCharClassCollision_ovb0107 : base::reflection::ReflectedObject {
    u8 unk_0x8[0x50];
    base::global::CRntString path;  // 0x58
    u8 unk_0x58_end[0x30 - sizeof(base::global::CRntString)];
    bool active;   // 0x88
    bool field_0x89;
    u8 pad_0x8a[0x8c - 0x8a];
    base::math::CVector3D v3SpawnPointCollisionSizeInc;  // 0x8c
    game::logic::collision::EColMat eDefaultCollisionMaterial;  // 0x98
    base::global::CRntSmallDictionary<base::global::CStrId, game::logic::collision::EColMat>
        mExplicitCollisionMaterials;  // 0xa0
    bool bShouldIgnoreSlopeSupport;  // 0xc8
    bool bForceSlopeDirectionOnFloorHit;  // 0xc9
};
static_assert(__builtin_offsetof(UnkCharClassCollision_ovb0107, active) == 0x88, "layout");
static_assert(__builtin_offsetof(UnkCharClassCollision_ovb0107, v3SpawnPointCollisionSizeInc) == 0x8c, "layout");
static_assert(__builtin_offsetof(UnkCharClassCollision_ovb0107, eDefaultCollisionMaterial) == 0x98, "layout");
static_assert(__builtin_offsetof(UnkCharClassCollision_ovb0107, mExplicitCollisionMaterials) == 0xa0, "layout");
static_assert(__builtin_offsetof(UnkCharClassCollision_ovb0107, bForceSlopeDirectionOnFloorHit) == 0xc9, "layout");
static_assert(sizeof(UnkCharClassCollision_ovb0107) == 0xd0, "layout");
