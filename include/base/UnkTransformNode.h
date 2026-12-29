#pragma once

// A node of a transform hierarchy (src/base/UnkUnit32/UnkTransformNode.cpp).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkTransformNode {
    UnkTransformNode* parent;      // +0x0
    UnkTransformNode* first;       // +0x8
    UnkTransformNode* prev;        // +0x10
    UnkTransformNode* next;        // +0x18
    u8 unk_0x20[0x64];
    u32 local[16];                 // +0x84: the matrix the node sits at under its parent, when `attached`
    s32 slot;                      // +0xc4
    s32 count;                     // +0xc8
    bool attached;                 // +0xcc
    bool field_0xcd;               // when set, a child's arrival updates the node (fn_7100025d10)
};
