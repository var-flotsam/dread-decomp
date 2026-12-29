#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkSceneHolder_b50a5 {
    u8 unk_0x0[0x50];
    void* scene;
};

struct UnkFollowOwner_b0151 {
    u8 pad_0x0[0x228];
    UnkSceneHolder_b50a5* field_0x228;
};

struct UnkFollowParent_b0151 {
    u8 pad_0x0[0x10];
    UnkFollowOwner_b0151* owner;  // 0x10
};

struct UnkFollowEffect_b0151 {
    u8 pad_0x0[0x8];
    UnkFollowParent_b0151* parent;  // 0x8
    u8 pad_0x10[0x8];
    void* effect;  // 0x18
};
