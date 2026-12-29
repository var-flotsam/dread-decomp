#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.

// A node of CEmmySearchingAction's path: a 0x20-byte step and the next node.
template <class Step>
struct UnkPathStepNode {
    Step step;
    UnkPathStepNode* next;  // 0x20
};
