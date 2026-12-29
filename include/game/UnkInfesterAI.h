#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

// The movement's point at +0x974, which the length of the first side is measured from.
struct UnkShotLimits_l5c6b28 {
    f32 x;
    f32 y;
    UnkShotLimits_l5c6b28(const UnkShotLimits_l5c6b28& o) : x(o.x), y(o.y) {}
};

struct UnkInfesterAIState_l5c6b28 {
    u8 pad_0x0[0x518];
    u32 mode;  // 0x518
};

// The AI's shooting state (+0x146c8).
struct UnkInfesterShot_l5c6b28 {
    UnkInfesterAIState_l5c6b28* state;
    u8 pad_0x8[0xd];
    bool ready;  // 0x15
};

struct UnkInfesterOwner_l5cc54c;
struct UnkInfesterAI_l5c6b28 {
    u8 pad_0x0[0x30];
    UnkInfesterOwner_l5cc54c* owner;  // 0x30
    u8 pad_0x38[0x7];
    u8 field_0x3f;
    u8 pad_0x40[0x146c8 - 0x40];
    UnkInfesterShot_l5c6b28 shot;  // 0x146c8
};
