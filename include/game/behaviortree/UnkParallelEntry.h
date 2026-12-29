#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.

struct UnkSelectorNode_A2_b68;

// A node of CParallel's list of running children.
struct UnkParallelEntry {
    UnkSelectorNode_A2_b68* node;
    UnkParallelEntry* next;
};
