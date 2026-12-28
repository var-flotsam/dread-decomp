#pragma once

// The pattern of balls of CCharClassBigkranXSpitAttack (its oOffsetPatternConfig): the reflected value types
// SBigkranXSpitLaunchPatternStep, TBigkranXSpitLaunchPattern and SBigkranXSpitLaunchConfig. None has a virtual table.
// The members' names, types and offsets are those their reflection registers (fn_71003eb5d4 and fn_71003ec95c in
// src/reflection/registration_00.cpp), the sizes their descriptors' (src/reflection/class_descriptors_00.cpp); the
// array's element is the one its key-element pair names (fn_71003ebba0 there).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <cstddef>

#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "types.h"

// One ball of a pattern.
struct SBigkranXSpitLaunchPatternStep {
    f32 fHorizontalOffset;  // 0x0
    f32 fVerticalOffset;    // 0x4
    f32 fTimeForNextBall;   // 0x8
};
static_assert(sizeof(SBigkranXSpitLaunchPatternStep) == 0xc, "SBigkranXSpitLaunchPatternStep size");

struct TBigkranXSpitLaunchPattern : base::global::CRntVector<SBigkranXSpitLaunchPatternStep> {};

struct SBigkranXSpitLaunchConfig {
    TBigkranXSpitLaunchPattern tPattern;  // 0x0
    base::global::CStrId sName;           // 0x28
};
static_assert(sizeof(SBigkranXSpitLaunchConfig) == 0x30, "SBigkranXSpitLaunchConfig size");
static_assert(offsetof(SBigkranXSpitLaunchConfig, sName) == 0x28, "SBigkranXSpitLaunchConfig::sName");
