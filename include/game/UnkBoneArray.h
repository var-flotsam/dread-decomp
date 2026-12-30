#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkCloneCalls.h"
#include "game/UnkBone_0x98.h"
#include "types.h"

struct UnkBoneArrayTag;

struct UnkBoneArray {
    u8 pad_0x0[0x8];
    union {
        UnkBone_0x98* bones;
        base::UnkKeyedArray<UnkBoneArrayTag, u64, UnkBone_0x98> by_key;
    };
    u8 pad_0x20[0x10];
    bool field_0x30;
};
