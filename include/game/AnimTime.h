#pragma once

// Times on an animation's clock and the two parts of an ActionInsertRequest built from them. All names here
// are inferred: no reflection type, RTTI, string or mercury-engine-data-structures entry names these structs
// (the reflected track classes have only the float properties fBlendTime, fToFrame and iFrame that fill them).
// The evidence is in the comments; the functions are in unit 1730 (src/game/UnkAnimTime.cpp).
#include "types.h"

// The units a time can be in; fn_7100b8deec converts a time from one to another on an animation's clock.
enum AnimTimeUnit : s32 {
    kAnimTimeFrames = 0,
    kAnimTimeSeconds = 1,
    kAnimTimeFraction = 2,           // of the animation's whole length
    kAnimTimeNoUnit = 0x7fffffff,    // the unit of the default blend times (0x710164b958, 0x710164b968)
};

// A time: a value in a unit. CCharClassToStateTrack's and CCharClassTweakActionBaseTrack's request fillers
// (0x7100d2a9bc, 0x7100d2c654) store fBlendTime here with unit 1.
struct AnimTime {
    f32 value;
    s32 unit;
};
static_assert(sizeof(AnimTime) == 0x8, "AnimTime layout");

// What an AnimTimeRef is measured from: an absolute time, the playing animation's position, or that position
// counted back from the end (fn_7100b8dff0 resolves each to seconds).
enum AnimTimeOrigin : s32 {
    kAnimTimeAbsolute = 0,
    kAnimTimeFromPlayer = 1,
    kAnimTimeFromPlayerToEnd = 2,
};

// A point on an animation's clock: an origin, a unit and a value. The start of an ActionInsertRequest:
// fn_7100b8dff0 turns it into seconds; InitActionEnumStatics (0x7100b8e430) writes the unit's eight presets
// (0x7172769740 to 0x7172769794, each origin with each unit); 0x7100d2c654 stores fToFrame as an absolute
// value in frames and 0x7100d2a9bc iFrame, or the "from player" preset in frames or as a fraction for
// CCharClassToStateTrack's eMaintainFrameMode Frame and Pct.
struct AnimTimeRef {
    s32 origin;
    s32 unit;
    f32 value;
};
static_assert(sizeof(AnimTimeRef) == 0xc && alignof(AnimTimeRef) == 0x4, "AnimTimeRef layout");

// The blend time of an ActionInsertRequest: a key and a time. The request fillers above store fBlendTime here
// when it is not negative, with the key -1; the defaults (0x710164b958, 0x710164b968) are key -1, no unit and
// -1.0 or 0.0. The track's request handler (fn_710070dffc) uses the time when it is not negative, else the
// action's own blend time, and does not read the key; every writer found stores -1 there.
struct ActionBlendTime {
    u64 key;
    AnimTime time;
};
static_assert(sizeof(ActionBlendTime) == 0x10, "ActionBlendTime layout");
