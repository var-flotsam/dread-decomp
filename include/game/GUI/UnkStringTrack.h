#pragma once

// A display object track (GUI::IDisplayObjectTrack unit) whose keys are strings, and the function that samples it.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntString.h"
#include "types.h"

struct UnkStringKey_lb1a1d0 {
    s32 time;
    base::global::CRntString value;  // 0x8
};
static_assert(sizeof(UnkStringKey_lb1a1d0) == 0x38, "UnkStringKey_lb1a1d0 layout");

struct UnkStringKeys_lb1a1d0 {
    UnkStringKey_lb1a1d0* data;
    u32 count;
};

struct UnkStringTrack_lb1a1d0 {
    u8 pad_0x0[0x28];
    u64 key;        // 0x28
    u8 pad_0x30[0x8];
    u32 mode;       // 0x38
    s32 loopStart;  // 0x3c
    UnkStringKeys_lb1a1d0 keys;
};

// The text of the last key at or before `time`.
base::global::CRntString fn_7100b1a1d0(UnkStringTrack_lb1a1d0* track, s32 time, bool loop);
