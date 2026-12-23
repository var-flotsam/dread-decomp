#pragma once

// SDropProbabilities, a reflected struct (reflection: size 0x90): what an enemy or a block drops and how likely each
// thing is. Members, types and defaults are its reflection's (src/reflection/SDropProbabilities.cpp), its enums'
// names and values the reflected enums' own. Written by hand because it has no virtual table, which
// tools/gen_classes.py gives every root class. Its default constructor is fn_71007c7ddc, its copy and move
// constructors (implicit) fn_71007c8028 and fn_71007c80d0 (src/game/SDropProbabilities/fn_71007c8028.cpp has its own
// view of the words they copy). tools/tu_map.py unit 1224, 0x71007c5e88-0x71007c86a0. It is spelled without the
// reflected name's S while the generated reflection sources still define a namespace of that name.
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "types.h"

struct DropProbabilities {
    enum class SDir : s32 {
        None = 0,
        Front = 1,
        Back = 2,
        Up = 3,
        Down = 4,
        FrontUp = 5,
        FrontDown = 6,
        BackUp = 7,
        BackDown = 8,
        Player = 9,
        Invalid = 0x7fffffff,
    };
    enum class SType : s32 {
        None = 0,
        Default = 1,
        Melee = 2,
        Invalid = 0x7fffffff,
    };

    s32 iMinNumOfDroppedItems;
    s32 iMaxNumOfDroppedItems;
    s32 iMaxItemTypeMin;  // -1: no maximum
    s32 iMaxItemTypeMax;  // -1: no maximum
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
    base::math::CVector3D vNodeOffset;
    base::math::CVector3D vRawOffset;
    SDir eDirToDrop;
    SType eType;
    bool bStrictDir;
    bool bForceAttract;
    bool bAutomaticGrab;
};
static_assert(sizeof(DropProbabilities) == 0x90, "DropProbabilities size");
static_assert(__builtin_offsetof(DropProbabilities, iXCellsToDrop) == 0x2c, "DropProbabilities::iXCellsToDrop");
static_assert(__builtin_offsetof(DropProbabilities, sNodeToDrop) == 0x60, "DropProbabilities::sNodeToDrop");
static_assert(__builtin_offsetof(DropProbabilities, eDirToDrop) == 0x80, "DropProbabilities::eDirToDrop");
static_assert(__builtin_offsetof(DropProbabilities, bAutomaticGrab) == 0x8a, "DropProbabilities::bAutomaticGrab");

void fn_71007c7ddc(void*);
