// Copy constructors of classes over a base copied out of line (fn_7100067ebc): after the base,
// each sets its vtable and copies its members in order (string ids and file paths with their
// references, runs of plain bytes as one block, arrays with their settings). Most have two
// identical copies. Some go through a middle class whose vtable is set first.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/UnkCloneRecords.h"
#include "base/global/CRntVector.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CName.h"
#include "base/global/CStrId.h"
#include "game/UnkTimelineEventParams_lbc844c.h"
#include "types.h"

using base::global::CFilePathStrId;
using base::global::CStrId;

class CEntity;

extern char unk_7101aa0988[];  // the middle class's vtable
extern char unk_7101aa0958[];
extern char unk_7101aa5ad0[];

template <char* Vtable>
struct UnkEventBase_ba22f0 {
    char* vtable;
    u32 field_0x8;

    UnkEventBase_ba22f0(const UnkEventBase_ba22f0& other) {
        fn_7100067ebc(reinterpret_cast<char*>(this), reinterpret_cast<const char*>(&other));
        vtable = Vtable + 0x10;
    }
};

struct UnkIdBytesRecord : UnkEventBase_ba22f0<unk_7101aa0988> {
    CStrId sName;
    bool bActive;
    bool bDisableOnEmpty;
    bool bDeleteOnEmpty;
};

template <char* Vtable>
static inline void CopyRecord(UnkIdBytesRecord* self, const UnkIdBytesRecord* other) {
    new (self) UnkIdBytesRecord(*other);
    self->vtable = Vtable + 0x10;
}

void fn_7100ba22f0(UnkIdBytesRecord* self, const UnkIdBytesRecord* other) { CopyRecord<unk_7101aa0958>(self, other); }
void fn_7100ba2370(UnkIdBytesRecord* self, const UnkIdBytesRecord* other) { CopyRecord<unk_7101aa0958>(self, other); }
void fn_7100cbe90c(UnkIdBytesRecord* self, const UnkIdBytesRecord* other) { CopyRecord<unk_7101aa5ad0>(self, other); }
void fn_7100cbe98c(UnkIdBytesRecord* self, const UnkIdBytesRecord* other) { CopyRecord<unk_7101aa5ad0>(self, other); }

// Classes directly over the base: N string ids from 0x10, then Bytes plain bytes.
template <u32 N, u32 Bytes>
struct UnkIdsRecord;

extern char unk_7101aa5500[];
extern char unk_7101aa5b60[];
extern char unk_7101aa6440[];
extern char unk_7101aa1708[];
extern char unk_7101aa1b88[];

template <>
struct UnkIdsRecord<1, 0x2d> : UnkEventBase_ba22f0<unk_7101aa5500> {
    CStrId sAction;
    f32 fProbability;
    bool bPlayerOnViewDir;
    bool bCheckPlayerNotInvulnerable;
    bool bCheckPlayerInvulnerable;
    f32 fCheckPlayerMaxDistance;
    f32 fCheckPlayerMinDistance;
    f32 fCheckPlayerMinUpDistance;
    f32 fCheckPlayerMaxUpDistance;
    f32 fCheckNavPathMaxDistance;
    f32 fCheckNavPathMinDistance;
    s32 iFrame;
    s32 iBehaviorPresetMin;
    s32 iBehaviorPresetMax;
    bool bCheckInCombat;
};

template <>
struct UnkIdsRecord<2, 0x1c> : UnkEventBase_ba22f0<unk_7101aa5b60> {
    CStrId sFXId;
    CStrId sMaterialName;
    s32 ePropertyName;
    s32 eStage;
    f32 fColorR;
    f32 fColorG;
    f32 fColorB;
    f32 fColorA;
    f32 fHDR;
};

template <>
struct UnkIdsRecord<3, 0> : UnkEventBase_ba22f0<unk_7101aa6440> {
    CStrId sLUAFunction;
    CStrId sParam1;
    CStrId sParam2;
};

template <>
struct UnkIdsRecord<4, 4> : UnkEventBase_ba22f0<unk_7101aa1708> {
    CStrId sNamePower;
    CStrId sNameVaria;
    CStrId sNameGravity;
    CStrId sNameHyper;
    s32 ePlayOnly;
};

template <>
struct UnkIdsRecord<4, 0x15> : UnkEventBase_ba22f0<unk_7101aa1b88> {
    CStrId sNode;
    CStrId sActor;
    CStrId sFXId;
    CStrId sMaterialName;
    s32 ePropertyName;
    s32 eStage;
    f32 fColorASrc;
    f32 fColorADst;
    f32 fTime;
    bool bLocalPosition;
};

#define COPY_IDS(addr, n, bytes)                                                         \
    void fn_##addr(UnkIdsRecord<n, bytes>* self, const UnkIdsRecord<n, bytes>* other) { \
        new (self) UnkIdsRecord<n, bytes>(*other);                                       \
    }

COPY_IDS(7100cac920, 1, 0x2d)
COPY_IDS(7100cac9a0, 1, 0x2d)
COPY_IDS(7100cc074c, 2, 0x1c)
COPY_IDS(7100cc07e0, 2, 0x1c)
COPY_IDS(7100ce0aa4, 3, 0)
COPY_IDS(7100ce0b3c, 3, 0)
COPY_IDS(7100bca50c, 4, 4)
COPY_IDS(7100bca5c8, 4, 4)
COPY_IDS(7100bd8670, 4, 0x15)
COPY_IDS(7100bd8734, 4, 0x15)

// A file path at 0x10, string ids at 0x18 and 0x48 around 0x25 plain bytes.
extern char unk_7101aa5d48[];

struct UnkPathIdsRecord : UnkEventBase_ba22f0<unk_7101aa5d48> {
    CFilePathStrId sSoundID;
    CStrId sNode;
    f32 fVolume;
    f32 fRadiusMinAttenuation;
    f32 fRadiusMaxAttenuation;
    f32 fPitch;
    bool bStopOnChangeAnim;
    bool bStopOnEntityDead;
    f32 fFadeInTime;
    f32 fFadeOutTime;
    f32 fStopInTime;
    f32 fRumbleGainOverride;
    bool bRumbleSync;
    CStrId sType;
};

static inline void CopyPathIds(UnkPathIdsRecord* self, const UnkPathIdsRecord* other) {
    new (self) UnkPathIdsRecord(*other);
}

void fn_7100cc7c1c(UnkPathIdsRecord* self, const UnkPathIdsRecord* other) { CopyPathIds(self, other); }
void fn_7100cc7ce4(UnkPathIdsRecord* self, const UnkPathIdsRecord* other) { CopyPathIds(self, other); }

// An array of 8-byte values at 0x10 (base::global::CRntVector's layout: takes the source's settings,
// reserves its capacity and copies the elements), then 16 plain bytes.
extern char unk_7101aa1a68[];

struct UnkArrayRecord : UnkEventBase_ba22f0<unk_7101aa1a68> {
    base::global::CRntVector<CEntity*> entities;
    base::global::CName sEntityName;
    f32 fSpeed;
    bool bState;
    bool bUseTransitionAnims;
    bool bPlaySFX;
    u8 field_0x47;
};

static inline void CopyArrayRecord(UnkArrayRecord* self, const UnkArrayRecord* other) {
    new (self) UnkArrayRecord(*other);
}

void fn_7100bd4a48(UnkArrayRecord* self, const UnkArrayRecord* other) { CopyArrayRecord(self, other); }
void fn_7100bd4b38(UnkArrayRecord* self, const UnkArrayRecord* other) { CopyArrayRecord(self, other); }

// 16 plain bytes at 0xc, then eight string ids from 0x20.
extern char unk_7101aa16a8[];

struct UnkBytesIdsRecord {
    char* vtable;
    u8 unk_0x8[0x4];
    UnkTimelineEventParams_lbc844c params;
    CStrId ids[8];
};

static inline void CopyBytesIds(UnkBytesIdsRecord* self, const UnkBytesIdsRecord* other) {
    fn_7100067ebc(reinterpret_cast<char*>(self), reinterpret_cast<const char*>(other));
    self->vtable = unk_7101aa16a8 + 0x10;
    self->params = other->params;
    for (u32 i = 0; i < 8; ++i)
        new (&self->ids[i]) CStrId(other->ids[i]);
}

void fn_7100bc7d14(UnkBytesIdsRecord* self, const UnkBytesIdsRecord* other) { CopyBytesIds(self, other); }
void fn_7100bc7e48(UnkBytesIdsRecord* self, const UnkBytesIdsRecord* other) { CopyBytesIds(self, other); }

// A middle class (vtable 0x7101aa1be8) of a file path, string ids and plain bytes, and the
// class's own file paths at 0x70..0x88.
extern char unk_7101aa1be8[];
extern char unk_7101aa1c90[];

struct UnkCameraEvent_ba22f0 : UnkEventBase_ba22f0<unk_7101aa1be8> {
    CFilePathStrId sAnimationPath;
    bool bRawChange;
    f32 fInitInterpTime;
    f32 fExitInterpTime;
    CStrId sExitInterpCurve;
    bool bExitInterpStoringValues;
    CStrId sStartCallback;
    CStrId sEndCallback;
    bool bHideGUI;
    bool bInitialInterp;
    bool bInvertSide;
    bool bInvertAng;
    s32 iIniFrame;
    f32 fInitInterpFactor;
    bool bExitWantsToForceEntitiesInFOV;
    bool bResetInterpOnPossess;
    f32 fDuration;
    bool bReplaceCurrentCameraAnimation;
    CStrId sAnimID;
    bool bUpdateGoalParamsOnExitInterpolation;
    bool bLoopAnim;
    bool bUseRelativeAnimTime;
    bool bUseBoundaries;
};

struct UnkMixedRecord : UnkCameraEvent_ba22f0 {
    CFilePathStrId paths[4];
};
static_assert(sizeof(UnkMixedRecord) == 0x90, "layout");

void fn_7100bde12c(UnkMixedRecord* self, const UnkMixedRecord* other) {
    new (static_cast<UnkCameraEvent_ba22f0*>(self)) UnkCameraEvent_ba22f0(*other);
    self->vtable = unk_7101aa1c90 + 0x10;
    for (u32 i = 0; i < 4; ++i)
        new (&self->paths[i]) CFilePathStrId(other->paths[i]);
}

// Plain bytes and string ids, then an array of string ids at 0x90 (base::global::CRntVector's layout,
// with an out-of-line Reserve, fn_710000542c): takes the source's settings, reserves its capacity
// and appends each id, growing like PushBack (including its hang).
extern char unk_7101aa5860[];

struct UnkIdArrayRecord_ba22f0 : UnkEventBase_ba22f0<unk_7101aa5860> {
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
    f32 fXParasiteYellowTypeProbability;
    f32 fXParasiteGreenTypeProbability;
    f32 fXParasiteRedTypeProbability;
    f32 fXParasiteOrangeTypeProbability;
    f32 fMinDistance;
    f32 fMaxDistance;
    f32 fMaxZDisp;
    CStrId sNode;
    f32 fOffsetX;
    f32 fOffsetY;
    f32 fOffsetZ;
    f32 fRawOffsetX;
    f32 fRawOffsetY;
    f32 fRawOffsetZ;
    CStrId sDirection;
    bool bStrictDirection;
    bool bForceAttract;
    bool bIgnoreAttractionRadius;
    bool bDoNotDropWithNormalMelee;
    s32 eType;
    CStrId sNodes;
    base::UnkStrIdVec node_ids;
};
static_assert(sizeof(UnkIdArrayRecord_ba22f0) == 0xb8, "layout");

void fn_7100cb8310(UnkIdArrayRecord_ba22f0* self, const UnkIdArrayRecord_ba22f0* other) {
    new (self) UnkIdArrayRecord_ba22f0(*other);
}

// Eight file paths, then string ids around plain bytes.
extern char unk_7101aa63e0[];

struct UnkPathsRecord {
    char* vtable;
    u8 unk_0x8[0x8];
    CFilePathStrId paths[8];
    CStrId id_0x50;
    u8 data_0x58[0x2a];
    CStrId id_0x88;
    CStrId id_0x90;
    u32 eSoundType;
};

void fn_7100cded48(UnkPathsRecord* self, const UnkPathsRecord* other) {
    fn_7100067ebc(reinterpret_cast<char*>(self), reinterpret_cast<const char*>(other));
    self->vtable = unk_7101aa63e0 + 0x10;
    for (u32 i = 0; i < 8; ++i)
        new (&self->paths[i]) CFilePathStrId(other->paths[i]);
    new (&self->id_0x50) CStrId(other->id_0x50);
    __builtin_memcpy(self->data_0x58, other->data_0x58, sizeof(self->data_0x58));
    new (&self->id_0x88) CStrId(other->id_0x88);
    new (&self->id_0x90) CStrId(other->id_0x90);
    self->eSoundType = other->eSoundType;
}
