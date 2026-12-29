#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/StringPool.h"

// A node of unit 2648's map by string id: its key, its value and the bucket chain. The value is 0x5e0 bytes, seen
// through each source's own view of it, `Entry`; the chain is then at 0x5e8.
template <class Entry>
struct UnkIdNodeOf {
    base::global::StringPoolEntry* key;
    Entry value;         // 0x8
    UnkIdNodeOf* chain;  // 0x5e8
};
