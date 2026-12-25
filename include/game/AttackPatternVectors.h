#pragma once

// What spells the reflected collections of an attack's launch patterns as members of its character class or of its
// enemy's: arrays of owned patterns, arrays of such arrays, and two arrays that hold their elements in place
// (CCooldownXBossFireWallDef's tFireBalls, CCooldownXBossLavaDropsDef's tActions). The arrays of owned tentacles and
// of owned bone lists of the enemies are here too. A member of one needs no more of the element's class than its name.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <memory>

#include "base/global/CRntVector.h"
#include "types.h"

class CAcidBlobsLaunchPattern;
class CBouncingCreaturesLaunchPattern;
class CChozoRobotSoldierCannonShotPattern;
class CCooldownXBossFireBallDef;
class CCooldownXBossFireWallDef;
class CCooldownXBossLavaCarpetDef;
class CCooldownXBossLavaDropsMovementDef;
class CKraidSpinningNailsDef;
class COffset;
class CPattern;
class CPolypFallPattern;
class CShootDCBones;
class CTentacle;

// The reflected collection of CPattern's tOffsets; its element is the one its key-element pair names (fn_7100611c40 in
// src/reflection/registration_00.cpp).
struct TPatterns : base::global::CRntVector<COffset> {};
