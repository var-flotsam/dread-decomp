#pragma once

// How an area hurts who is in it: the reflected value types CDamageTriggerConfig (CDamageTriggerComponent's oConfig)
// and CLavaPoolConfig (CLavaPoolComponent's oConfig). Neither has a virtual table. The members' names, types and offsets
// are those their reflection registers (fn_7100a4a5c4 and fn_71008fb2b4 in src/reflection/registration_01.cpp), the
// sizes their descriptors' (src/reflection/class_descriptors_00.cpp).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct CDamageTriggerConfig {
    f32 fDamagePerTime;           // 0x0
    f32 fInBetweenDamageTime;     // 0x4
    f32 fInitTimeDamageIncrease;  // 0x8
    f32 fDamageIncreaseAmount;    // 0xc
    f32 fMaxDamage;               // 0x10
};
static_assert(sizeof(CDamageTriggerConfig) == 0x14, "CDamageTriggerConfig size");

struct CLavaPoolConfig {
    f32 fDamagePerTime;           // 0x0
    f32 fInBetweenDamageTime;     // 0x4
    f32 fInitTimeDamageIncrease;  // 0x8
    f32 fDamageIncreaseAmount;    // 0xc
    f32 fMaxDamage;               // 0x10
};
static_assert(sizeof(CLavaPoolConfig) == 0x14, "CLavaPoolConfig size");
