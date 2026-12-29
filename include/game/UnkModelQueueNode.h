#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.

struct UnkItem_71011a91c4;

// A node of the model manager's list at +0xc8 (unit 2739), whose items go to fn_71011a91c4.
struct UnkModelQueueNode {
    UnkItem_71011a91c4* item;
    UnkModelQueueNode* next;
};
