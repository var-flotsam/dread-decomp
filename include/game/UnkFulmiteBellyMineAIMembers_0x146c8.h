#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "types.h"

struct UnkActor;
struct UnkBellyMineDef_l57c914;
struct UnkMovement_71010d08d4;

// The members CFulmiteBellyMineAIComponent has after its base's, at +0x146c8.
struct UnkFulmiteBellyMineAIMembers_0x146c8 {
    UnkMovement_71010d08d4* movement;  // 0x146c8
    UnkBellyMineDef_l57c914* field_0x146d0;
    u8 pad_0x146d8[0x10];
    f32 duration;  // 0x146e8
    f32 elapsed;   // 0x146ec
    UnkActor* field_0x146f0;
    bool field_0x146f8;
    bool field_0x146f9;
    bool field_0x146fa;
    bool field_0x146fb;
    bool field_0x146fc;
    u8 pad_0x146fd[3];
    u8 field_0x14700[0xc];
    bool field_0x1470c;
    u8 pad_0x1470d[0x27];
    f32 still_time;                  // 0x14734
    base::math::CVector3D position;  // 0x14738
    u8 pad_0x14744[0xc];
    bool field_0x14750;
    bool field_0x14751;
    f32 field_0x14754;
};
static_assert(sizeof(UnkFulmiteBellyMineAIMembers_0x146c8) == 0x90, "UnkFulmiteBellyMineAIMembers_0x146c8 layout");
