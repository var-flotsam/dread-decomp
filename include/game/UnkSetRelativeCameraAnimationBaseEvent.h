#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CFilePathStrId.h"
#include "base/global/CStrId.h"
#include "types.h"

// What the constructors of CCharClassSetRelativeCameraAnimationBaseEvent fill, its vtable a plain pointer.
struct UnkSetRelativeCameraAnimationBaseEvent {
    void* vtable;
    u8 unk_0x8[0x8];
    base::global::CFilePathStrId path_0x10;
    bool bRawChange;
    u32 field_0x1c;
    f32 fExitInterpTime;
    base::global::CStrId id_0x28;
    bool bExitInterpStoringValues;
    base::global::CStrId id_0x38;
    base::global::CStrId id_0x40;
    bool bHideGUI;
    bool bInitialInterp;
    u16 field_0x4a;
    u32 iIniFrame;
    f32 fInitInterpFactor;
    bool bExitWantsToForceEntitiesInFOV;
    bool bResetInterpOnPossess;
    f32 fDuration;
    bool bReplaceCurrentCameraAnimation;
    base::global::CStrId id_0x60;
    bool bUpdateGoalParamsOnExitInterpolation;
    bool bLoopAnim;
    bool bUseRelativeAnimTime;
    bool bUseBoundaries;
};
