// CCharClassSetRelativeCameraAnimationBaseEvent's unit (tools/tu_map.py): the event record's copy assignment:
// a u32, a file path id (+0x10), 12 bytes, a string id, a byte, two string ids, 21 plain bytes, a string id
// and a u32.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CFilePathStrId.h"
#include "base/global/CStrId.h"
#include "types.h"

using base::global::CFilePathStrId;
using base::global::CStrId;

struct UnkCameraEvent_b0141 {
    virtual ~UnkCameraEvent_b0141();
    UnkCameraEvent_b0141& operator=(const UnkCameraEvent_b0141& other)
        asm("_Z13fn_7100bdb724P20UnkCameraEvent_b0141PKS_");
    u32 field_0x8;
    CFilePathStrId path;  // 0x10
    bool bRawChange;  // 0x18
    f32 fInitInterpTime;
    f32 fExitInterpTime;
    CStrId id_0x28;
    bool bExitInterpStoringValues;  // 0x30
    CStrId id_0x38;
    CStrId id_0x40;
    bool bHideGUI;  // 0x48
    bool bInitialInterp;
    bool bInvertSide;
    bool bInvertAng;
    s32 iIniFrame;
    f32 fInitInterpFactor;
    bool bExitWantsToForceEntitiesInFOV;
    bool bResetInterpOnPossess;
    f32 fDuration;
    bool bReplaceCurrentCameraAnimation;
    CStrId id_0x60;
    bool bUpdateGoalParamsOnExitInterpolation;  // 0x68
    bool bLoopAnim;
    bool bUseRelativeAnimTime;
    bool bUseBoundaries;
};

UnkCameraEvent_b0141& UnkCameraEvent_b0141::operator=(const UnkCameraEvent_b0141& other) = default;
