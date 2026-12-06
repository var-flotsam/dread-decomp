#pragma once

// ActionInsertRequest (inferred name; no reflection type, RTTI or string names it): the 0x30-byte request to
// insert an action into an animation track. CCharClassTweakActionBaseTrack's request filler (0x7100d2c654)
// fills one from the track: the action's id from sAction, a time of fBlendTime seconds, a start of fToFrame
// and oAditionalActionInsertFlags; CAnimationComponent_SendActionRequestRecordToTrack (0x7101176ea8) sends one
// to a track unless its id is -1. Its default (as 0x710098db28 builds it): no action (-1), the time at
// 0x710164b958, the start at 0x7172769740, no insert flags and the all-flags mask.
#include "game/TActionInsertFlagset.h"
#include "game/UnkS16.h"
#include "game/UnkTU1730.h"
#include "types.h"

// A start setting of 12 bytes at 4-byte alignment: a kind word (the kind in the low half, a mode in the high;
// InitActionEnumStatics, 0x7100b8e430, writes the unit's eight) and a value (0x7100d2c654 stores fToFrame).
// The same bytes as UnkS12, which the animation component's signatures take. Name and meaning are placeholders.
struct __attribute__((packed, aligned(4))) UnkTrackBlend {
    u64 kind;
    f32 value;
};
static_assert(sizeof(UnkTrackBlend) == 0xc, "UnkTrackBlend layout");

struct ActionInsertRequest {
    s64 action;                       // 0x0: the action's id, -1 for none
    UnkS16 time;                      // 0x8
    UnkTrackBlend start;              // 0x18
    TActionInsertFlagset insertFlags; // 0x24: 0x7100d2c654 ORs the track's oAditionalActionInsertFlags in
    TActionInsertFlagset mask;        // 0x28: all flags by default; 0x7101177044 takes it beside the flags

    ActionInsertRequest(UnkS16 time_, UnkTrackBlend start_, u32 mask_)
        : action(-1), time(time_), start(start_), insertFlags(), mask{mask_} {}
    ActionInsertRequest(s64 action_, UnkS16 time_, UnkTrackBlend start_, u32 insertFlags_, u32 mask_)
        : action(action_), time(time_), start(start_), insertFlags{insertFlags_}, mask{mask_} {}

    // The default time and start (0x710164b958 and 0x7172769740).
    static const UnkS16& DefaultTime() { return reinterpret_cast<const UnkS16&>(g_unk_710164b958); }
    static const UnkTrackBlend& DefaultStart() { return reinterpret_cast<const UnkTrackBlend&>(g_unk_7172769740); }
};
static_assert(sizeof(ActionInsertRequest) == 0x30, "ActionInsertRequest layout");
