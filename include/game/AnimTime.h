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
    AnimTimeUnit unit;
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
    AnimTimeOrigin origin;
    AnimTimeUnit unit;
    f32 value;
};
static_assert(sizeof(AnimTimeRef) == 0xc && alignof(AnimTimeRef) == 0x4, "AnimTimeRef layout");

// The blend time of an ActionInsertRequest: a word whose role is not known, and a time. The request fillers
// above store fBlendTime here when it is not negative; the defaults (0x710164b958, 0x710164b968) have no unit
// and -1.0 or 0.0. The track's request handler (fn_710070dffc) uses the time when it is not negative, else the
// action's own blend time, and never reads the request's field_0x0: it builds the track's own record of the
// same shape with -1 there. fn_7100c9619c passes that record's word, beside the time's value and unit, to
// slot 0x40 of the object at the track's +0x18; what that slot does with it has not been read. Every writer
// found, of requests and of the four callers' track records, stores -1, so nothing yet gives the word a
// meaning.
struct ActionBlendTime {
    u64 field_0x0;
    AnimTime time;
};
static_assert(sizeof(ActionBlendTime) == 0x10, "ActionBlendTime layout");
