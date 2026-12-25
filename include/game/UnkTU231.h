#pragma once

// Unit 231 (msapi::res::CCameraAnimationResource): the relocation functions its files call in each other.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

// What moves a block: where the block is now is at +0x10.
struct UnkOwner_71001aa9dc {
    u8 pad_0x0[0x10];
    u64 block;  // 0x10
};

struct UnkNode_71001aa8c8;
struct Unk0_71001aa9dc;
void fn_71001aa8c8(UnkOwner_71001aa9dc* self, UnkNode_71001aa8c8* node, u64 from, u64 to);
void fn_71001aa9dc(UnkOwner_71001aa9dc* self, Unk0_71001aa9dc* refs, u64 from, u64 to);
