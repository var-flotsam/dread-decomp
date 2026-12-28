#pragma once

// One pattern of the Cooldown X boss's lava drops: how the four arms are held and the steps that follow. The
// object is a CCooldownXBossLavaDropsDef, whose members' names these are; that class has no header of its own yet
// (its reflection source still gives it a namespace of its name, which a class would clash with), so it is laid
// out here under a name of ours.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <memory>

#include "base/global/CRntVector.h"
#include "base/reflection/ReflectedClass.h"
#include "reflected/CCooldownXBossLavaDropsMovementDef.h"
#include "reflected/ELavaDropArmPos.h"
#include "types.h"

struct LavaDropPattern {
    virtual const base::reflection::CClass* refl_GetDynamicClass() const;
    virtual ~LavaDropPattern();

    ELavaDropArmPos eLeftUpArmPos;                                          // 0x8
    ELavaDropArmPos eLeftDownArmPos;                                        // 0xc
    ELavaDropArmPos eRightUpArmPos;                                         // 0x10
    ELavaDropArmPos eRightDownArmPos;                                       // 0x14
    base::global::CRntVector<CCooldownXBossLavaDropsMovementDef> tActions;  // 0x18
};
static_assert(sizeof(LavaDropPattern) == 0x40, "LavaDropPattern size");
