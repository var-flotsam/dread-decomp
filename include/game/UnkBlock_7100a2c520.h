#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "types.h"

// The block fn_7100a2c520, fn_7100a2c658 and fn_7100a2c798 pass to the callbacks of the listeners at +0xf8 of
// CTimelineComponent (game/TimelineListener.h names it TimelineMessage).
struct UnkBlock_7100a2c520 {
    u32 field_0x0;
    u64 field_0x8;
    base::global::CStrId field_0x10;
};
