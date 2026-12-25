#pragma once

// Times on an animation's clock and the two parts of an ActionInsertRequest built from them. All names here
// are inferred: no reflection type, RTTI, string or mercury-engine-data-structures entry names these structs
// (the reflected track classes have only plain properties that fill them: the floats fBlendTime and fToFrame,
// the int iFrame, and bMaintainFrame with its mode). The evidence is in the comments; the functions are in
// unit 1730 (src/game/UnkAnimTime.cpp).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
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
    kAnimTimeFromPlaying = 1,
    kAnimTimeFromPlayingToEnd = 2,
};

// A point on an animation's clock: an origin, a unit and a value. The start of an ActionInsertRequest:
// fn_7100b8dff0 turns it into seconds; InitActionEnumStatics (0x7100b8e430) writes the unit's eight presets
// (0x7172769740 to 0x7172769794: absolute frame 0, absolute fraction 1.0, and each of the two playing origins
// with each unit); 0x7100d2c654 stores fToFrame and 0x7100d2a9bc iFrame as an absolute value in frames or,
// with the flag at the track's +0x20 set (bMaintainFrame), the "from playing" preset in frames or as a
// fraction by the mode at +0x24.
struct AnimTimeRef {
    AnimTimeOrigin origin;
    AnimTimeUnit unit;
    f32 value;
};
static_assert(sizeof(AnimTimeRef) == 0xc && alignof(AnimTimeRef) == 0x4, "AnimTimeRef layout");

// The blend time of an ActionInsertRequest and of a track's playing action: the bone mask the blend is
// limited to, and a time. Of the request fillers above, 0x7100d2a9bc stores fBlendTime here when it is not
// negative, 0x7100d2c654 always; the defaults (0x710164b958, 0x710164b968) have no unit and -1.0 or 0.0. The
// track's request handler (fn_710070dffc) uses the time when it is not negative, else 0 when the playing
// action's definition has bit 2 of +0x34 set, or the new action's own blend time, and does not read the
// request's mask: it builds the track's own record with kNoBoneMask. fn_7100c9619c passes a track record's
// mask, time value and unit to the skeleton transformer's slot 0x40. The name rests on that slot (it is
// inferred): the blend transformer's override (fn_71000038f8, the only caller of fn_7100199ef4) looks a mask
// other than -1 up by this key in its skeleton's table of masks (fn_7100199ef4) and keeps the per-bone bytes
// found, which its blend step (fn_7100003afc) uses to blend only the bones marked 1; the base transformer
// ignores it. Most writers found store -1; fn_7100c9a818 (CSamusAimAction, slot 0x38) stores
// 0x424D34332A067652 for the recoil blends, and its caller fn_7100c97324 passes that blend on to
// fn_7100c9619c, so it reaches the transformer. The id is signed, as the two transformers take it: no code
// read orders it or does arithmetic on it (fn_71000038f8 tests it against -1, fn_7100199ef4 compares it for
// equality with each mask's 64-bit key, fn_7100c9619c only passes it on), so both spellings compile alike,
// and the one constant it is compared with is -1.
struct ActionBlendTime {
    s64 bone_mask_id;
    AnimTime time;
};
// No bone mask: the blend applies to every bone.
constexpr s64 kNoBoneMask = -1;
static_assert(sizeof(ActionBlendTime) == 0x10, "ActionBlendTime layout");
