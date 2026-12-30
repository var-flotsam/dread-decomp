#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkHashKeyObj.h"
#include "types.h"

// A node of a chained hash map (UnkMap_b218, game/UnkMap_b218.h) keyed by an object pointer (hashed by the two words
// at +0x30 of the object): its key, the links of the list of all nodes and the bucket chain.
struct UnkNode_7100248338 {
    UnkHashKeyObj* key;
    u8 pad_0x8[0x28];
    UnkNode_7100248338* next;   // 0x30
    UnkNode_7100248338* prev;   // 0x38
    UnkNode_7100248338* chain;  // 0x40

    // The list links, through accessors (their stores may alias each other).
    UnkNode_7100248338*& Next() { return next; }
    UnkNode_7100248338*& Prev() { return prev; }
};
