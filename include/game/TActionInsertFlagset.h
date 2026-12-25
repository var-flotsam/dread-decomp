#pragma once

// TActionInsertFlagset: the flags an action is inserted with. The engine reflects it under this name, with no
// namespace, as a flag set over a u32 with a bit per value of the reflected enum EActionInsertFlags; both are
// registered by InitActionEnumStatics (0x7100b8e430). CCharClassTweakActionBaseTrack's oAditionalActionInsertFlags
// holds one.
//
// src/reflection_types/ builds the flag set's descriptor and value operations from this definition
// (tools/gen_types.py, FLAGSET_HEADERS).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct TActionInsertFlagset {
    u32 bits = 0;
    bool operator==(const TActionInsertFlagset& other) const { return bits == other.bits; }
};
