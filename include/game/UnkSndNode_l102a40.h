#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.

template <class K>
struct UnkSndNode_l102a40 {
    K key;                      // 0x0
    void* value;                // 0x8
    UnkSndNode_l102a40* next;   // 0x10
    UnkSndNode_l102a40* prev;   // 0x18
    UnkSndNode_l102a40* chain;  // 0x20

    UnkSndNode_l102a40*& Prev() { return prev; }
};
