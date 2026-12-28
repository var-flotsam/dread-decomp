#pragma once

// UnkWordRecord_0x40: one definition for the 2 sources that each wrote it out.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntSmallDictionary.h"
#include "types.h"

// The reserve of a keyed array of 0x40-byte records with its storage (fn_7100015378): both arrays
// grow to `capacity`, the records copied word by word (the count reread for each) and the keys
// copied by a 64-bit index beside a 32-bit counter.
typedef u32 UnkAliasWord;

struct UnkWordRecord_0x40 {
    UnkAliasWord words[16];
};
