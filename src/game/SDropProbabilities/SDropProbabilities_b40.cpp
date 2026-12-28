// SDropProbabilities (reflection: size 0x90): its copy assignment (fn_71007c81d0), guarded against
// self-assignment. The layout is the one of
// src/game/SDropProbabilities/fn_71007c8028.cpp. fn_71007c7ddc and fn_71007c7fb8 are two identical
// copies of its default constructor: the defaults, an id built from "", the rest cleared.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CStrId.h"
#include "base/math/Vector3.h"
#include "game/SDropProbabilities.h"
#include "types.h"

struct UnkDropProbabilities_dp {
    s32 iMinNumOfDroppedItems;
    s32 iMaxNumOfDroppedItems;
    s32 iMaxItemTypeMin;
    s32 iMaxItemTypeMax;
    f32 fNothingProbability;
    f32 fLifeProbability;
    f32 fLifeBigProbability;
    f32 fMissileProbability;
    f32 fMissileBigProbability;
    f32 fPowerBombProbability;
    f32 fPowerBombBigProbability;
    s32 iXCellsToDrop;
    s32 iNumOfItemsToDropWithXCells;
    f32 fXParasiteYellowTypeProbability;
    f32 fXParasiteGreenTypeProbability;
    f32 fXParasiteRedTypeProbability;
    f32 fXParasiteOrangeTypeProbability;
    f32 fXParasiteMiniNothingProbability;
    f32 fXParasiteMiniYellowTypeProbability;
    f32 fXParasiteMiniGreenTypeProbability;
    f32 fMinDistance;
    f32 fMaxDistance;
    f32 fMaxZDisp;
    base::global::CStrId sNodeToDrop;
    base::math::Vector3 vNodeOffset;
    base::math::Vector3 vRawOffset;
    SDropProbabilities::SDir eDirToDrop;
    SDropProbabilities::SType eType;
    bool bStrictDir;
    bool bForceAttract;
    bool bAutomaticGrab;
};
static_assert(sizeof(UnkDropProbabilities_dp) == sizeof(SDropProbabilities), "UnkDropProbabilities_dp size");

UnkDropProbabilities_dp* fn_71007c81d0(UnkDropProbabilities_dp* self, const UnkDropProbabilities_dp* other) {
    if (self != other)
        *self = *other;
    return self;
}

struct UnkDropDefaults_dp : UnkDropProbabilities_dp {};

static inline void Init_dp(UnkDropDefaults_dp* self) {
    self->iMinNumOfDroppedItems = 1;
    self->iMaxNumOfDroppedItems = 1;
    self->iMaxItemTypeMin = -1;
    self->iMaxItemTypeMax = -1;
    self->fNothingProbability = 0.0f;
    self->fLifeProbability = 0.0f;
    self->fLifeBigProbability = 0.0f;
    self->fMissileProbability = 0.0f;
    self->fMissileBigProbability = 0.0f;
    self->fPowerBombProbability = 0.0f;
    self->fPowerBombBigProbability = 0.0f;
    self->iXCellsToDrop = 1;
    self->iNumOfItemsToDropWithXCells = 0;
    self->fXParasiteYellowTypeProbability = 0.0f;
    self->fXParasiteGreenTypeProbability = 0.0f;
    self->fXParasiteRedTypeProbability = 0.0f;
    self->fXParasiteOrangeTypeProbability = 0.0f;
    self->fXParasiteMiniNothingProbability = 0.0f;
    self->fXParasiteMiniYellowTypeProbability = 0.0f;
    self->fXParasiteMiniGreenTypeProbability = 0.0f;
    self->fMinDistance = -5.0f;
    self->fMaxDistance = 20.0f;
    self->fMaxZDisp = 10.0f;
    new (&self->sNodeToDrop) base::global::CStrId("", true);
    self->vNodeOffset.x = 0.0f;
    self->vNodeOffset.y = 0.0f;
    self->vNodeOffset.z = 0.0f;
    self->vRawOffset.x = 0.0f;
    self->vRawOffset.y = 0.0f;
    self->vRawOffset.z = 0.0f;
    self->eDirToDrop = SDropProbabilities::SDir::None;
    self->eType = SDropProbabilities::SType::None;
    self->bStrictDir = false;
    self->bForceAttract = false;
    self->bAutomaticGrab = false;
}

void fn_71007c7ddc(UnkDropDefaults_dp* self) { Init_dp(self); }

void fn_71007c7fb8(UnkDropDefaults_dp* self) { Init_dp(self); }
