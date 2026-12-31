#pragma once

// The merged statics block at 0x7101d47388: the frame callback's statistics (src/engine/HostArguments.cpp) between the
// data unit 2's static initialiser fills (src/base/global/fn_7100001570.cpp), laid out here as the compiler placed it.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "game/UnkStartPoint.h"
#include "types.h"

struct UnkFrameRate {
    f32 time;
    u32 frames;
};

struct UnkUnit2Statics {
    bool field_0x0;                // whether the player had the morph ball last frame
    u32 header;                    // 0x4: 6
    u32 field_0x8;                 // counts the frames
    f32 field_0xc;                 // adds up the frame times; at 0 or more it is cleared and fn_710109d0a0 runs
    alignas(8) UnkFrameRate field_0x10;  // cleared once its time passes 1
    base::global::CStrId binaries;  // 0x18
    base::global::CStrId sources;   // 0x20
    f32 limits[2];                 // 0x28: -1
    bool field_0x30;
    UnkStartPoint start;           // 0x38: 0x7101d473c0
};
static_assert(__builtin_offsetof(UnkUnit2Statics, start) == 0x38, "UnkUnit2Statics layout");
extern UnkUnit2Statics g_unk_7101d47388 __attribute__((visibility("hidden")));
