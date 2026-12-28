#pragma once

// How an enemy launches a series of balls: the reflected value types SLaunchPatternStep, TLaunchPattern and
// SLaunchConfig, with TLaunchConfigs, the array of them (CCharClassVulkranAIComponent's and
// CCharClassBigkranXAIComponent's launch configurations). None has a virtual table. The members' names, types and
// offsets are those their reflection registers (fn_71002c717c and fn_71002c85d8 in src/reflection/registration_00.cpp),
// the sizes their descriptors' (src/reflection/class_descriptors_00.cpp); the elements of the two arrays are those
// their key-element pairs name (fn_71002c781c, fn_71002c8e88 there).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <cstddef>

#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "types.h"

// One ball of a series.
struct SLaunchPatternStep {
    f32 fAngleOffsetDegs;  // 0x0
    f32 fSpeed;            // 0x4
    f32 fGravity;          // 0x8
    f32 fTimeForNextBall;  // 0xc
};
static_assert(sizeof(SLaunchPatternStep) == 0x10, "SLaunchPatternStep size");

struct TLaunchPattern : base::global::CRntVector<SLaunchPatternStep> {};

struct SLaunchConfig {
    TLaunchPattern tPattern;         // 0x0
    base::global::CStrId sName;      // 0x28
    f32 fCombatMinTimeBetweenBalls;  // 0x30
    f32 fCombatMaxTimeBetweenBalls;  // 0x34
    f32 fFloorMinAngleDegs;          // 0x38
    f32 fFloorMaxAngleDegs;          // 0x3c
    f32 fFloorMinAngleDegs2;         // 0x40
    f32 fFloorMaxAngleDegs2;         // 0x44
};
static_assert(sizeof(SLaunchConfig) == 0x48, "SLaunchConfig size");
static_assert(offsetof(SLaunchConfig, sName) == 0x28, "SLaunchConfig::sName");
static_assert(offsetof(SLaunchConfig, fFloorMaxAngleDegs2) == 0x44, "SLaunchConfig::fFloorMaxAngleDegs2");

struct TLaunchConfigs : base::global::CRntVector<SLaunchConfig> {};
