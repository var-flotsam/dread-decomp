#pragma once

// CPerceptionRuleSet and its three reflected subclasses (tools/tu_map.py unit of 0x71002ceb7c), as far as their
// reflection knows them: CCharClassAIComponent holds one of each subclass (oActivationPerceptionRuleSet,
// oStartDetectionPerceptionRuleSet, oExtendDetectionPerceptionRuleSet). Laid out by hand, not by tools/gen_classes.py:
// each subclass registers three members (eOverridedInFrustumMode, fInstantDetectionFrontDistance,
// fInstantDetectionBackDistance at 0x30, 0x44 and 0x48) that lie inside the root's bytes, and the root's copy
// constructor (refl_CopyConstruct, fn_71002d14ec) copies them with its own members, so they are the root's members
// here, named as the subclasses register them. The subclasses add no bytes (reflected size 0x60 for all four).
// Every other name and type is the root's own registration (src/reflection/CPerceptionRuleSet.cpp).
#include "base/reflection/CClass.h"
#include "types.h"

enum class ELOSMode : s32;
enum class ELOSCheckLevel : s32;
enum class EInFrustumMode : s32;

class CPerceptionRuleSet {
public:
    // The object's class (the getter's own name is not known) and the destructor, as the reflection functions
    // call them (ClassOf, Destroy): slots 0 and 1 of the virtual table.
    virtual const base::reflection::CClass* refl_GetDynamicClass() const;
    virtual ~CPerceptionRuleSet();

    f32 fTimeForTargetDetection;                     // 0x8
    f32 fTimeForTargetDetectionEnd;                  // 0xc
    bool bCanSeeThroughOpticCamo;                    // 0x10
    f32 fInvisibleDetectionTime;                     // 0x14
    bool bRequiresTargetInFront;                     // 0x18
    bool bRequiresLOSToTarget;                       // 0x19
    bool bRequiresDamaged;                           // 0x1a
    bool bRequiresShooted;                           // 0x1b
    bool bRequiresImpacted;                          // 0x1c
    ELOSMode eLOSMode;                               // 0x20
    ELOSCheckLevel eLOSCheckLevel;                   // 0x24
    f32 fMaxDistanceToTarget;                        // 0x28
    bool bShouldBeInFrustrum;                        // 0x2c
    EInFrustumMode eOverridedInFrustumMode;          // 0x30: registered by the subclasses
    bool bShouldBeTargetInAreaOfInterest;            // 0x34
    bool bUseStartAOIWhenEndAOIIsEmpty;              // 0x35
    bool bIsAreaOfInterestOptional;                  // 0x36
    bool bShouldTargetBeReachable;                   // 0x37
    bool bRequiresPathToTarget;                      // 0x38
    // Documented unknown (data/documented_unknowns.csv): not registered; zeroed by the subclasses' refl_Construct,
    // copied by the copy and move functions, read nowhere else in the binary.
    u8 field_0x39;
    bool bChangeAreaOfInterestOnDamage;              // 0x3a
    f32 fTimeToUseEndAOIAfterDamage;                 // 0x3c
    bool bCanDetectWhileFrozen;                      // 0x40
    bool bShouldBeInCurrentSubarea;                  // 0x41
    bool bShouldBeInCurrentSubareaFailSkipTimeWait;  // 0x42
    f32 fInstantDetectionFrontDistance;              // 0x44: registered by the subclasses
    f32 fInstantDetectionBackDistance;               // 0x48: registered by the subclasses
    bool bForceTargetDetectionByOtherSpawnGroupMember;  // 0x4c
    f32 fForceDetectionIfTargetBehindDist;           // 0x50
    f32 fForceDetectionIfTargetBehindTime;           // 0x54
    bool bForceIfDamaged;                            // 0x58
    f32 fForceIfDamagedTime;                         // 0x5c
};
static_assert(sizeof(CPerceptionRuleSet) == 0x60, "CPerceptionRuleSet size");

class CActivationPerceptionRuleSet : public CPerceptionRuleSet {
public:
    ~CActivationPerceptionRuleSet() override;
};
static_assert(sizeof(CActivationPerceptionRuleSet) == 0x60, "CActivationPerceptionRuleSet size");

class CStartDetectionPerceptionRuleSet : public CPerceptionRuleSet {
public:
    ~CStartDetectionPerceptionRuleSet() override;
};
static_assert(sizeof(CStartDetectionPerceptionRuleSet) == 0x60, "CStartDetectionPerceptionRuleSet size");

class CExtendDetectionPerceptionRuleSet : public CPerceptionRuleSet {
public:
    ~CExtendDetectionPerceptionRuleSet() override;
};
static_assert(sizeof(CExtendDetectionPerceptionRuleSet) == 0x60, "CExtendDetectionPerceptionRuleSet size");
