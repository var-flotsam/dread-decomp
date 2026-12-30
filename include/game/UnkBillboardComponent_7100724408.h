#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/CClass.h"
#include "game/UnkHolder_1161_b43a2.h"
#include "types.h"

// CBillboardComponent (reflected/CBillboardComponent.h), by the members fn_7100724408, fn_7100724668 and
// fn_7100724ecc read.
struct UnkBillboardComponent_7100724408 {
    u8 pad_0x0[0x10];
    base::reflection::ReflectedObject* field_0x10;
    u8 pad_0x18[0x38];
    UnkHolder_1161_b43a2* field_0x50;  // iNumGroups of them
    u8 pad_0x58[0xb8];
    s32 iNumGroups;  // 0x110
};

// What CBillboardCollisionComponent's +0x130 points to (UnkCountedObject_7100774318 in
// game/UnkCountedObject_7100774318.h is another view, whose pointer is loaded again at each read).
struct UnkBillboardComponentRef_7100724408 {
    u8 pad_0x0[0x10];
    UnkBillboardComponent_7100724408* field_0x10;
};
