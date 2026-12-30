#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkStrIdTable.h"
#include "base/math/CVector4D.h"
#include "game/UnkStateMachine_7100a09cd4.h"
#include "types.h"

struct UnkActor;
struct WeakHandle;

// A CWeightActivatedPlatformSmartObjectComponent as fn_7100a0b86c, fn_7100a0c900, fn_7100a09cd4 and fn_7100a0a2dc
// take it.
struct UnkWeightActivatedPlatform_7100a0b86c {
    u8 pad_0x0[0x30];
    UnkActor* field_0x30;
    u8 pad_0x38[0xb0 - 0x38];
    WeakHandle* usable;            // 0xb0
    WeakHandle* usable_component;  // 0xb8
    u8 pad_0xc0[0x160 - 0xc0];
    base::math::CVector4D field_0x160;
    u32 field_0x170;
    u32 field_0x174;
    u8 pad_0x178[0x180 - 0x178];
    UnkStateMachine_7100a09cd4 machine;  // 0x180
    u8 pad_0x230[0x570 - 0x230];
    UnkStrIdTableValue* values;  // 0x570
    u64* keys;
    u32 count;
    u8 pad_0x584[0x5a0 - 0x584];
    u64 field_0x5a0;
    bool field_0x5a8;
};
static_assert(__builtin_offsetof(UnkWeightActivatedPlatform_7100a0b86c, machine) == 0x180, "layout");
static_assert(__builtin_offsetof(UnkWeightActivatedPlatform_7100a0b86c, values) == 0x570, "layout");
static_assert(__builtin_offsetof(UnkWeightActivatedPlatform_7100a0b86c, field_0x5a8) == 0x5a8, "layout");
