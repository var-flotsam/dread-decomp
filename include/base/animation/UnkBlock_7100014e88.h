#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkTU23.h"
#include "types.h"

// A 0x38-byte object destroyed by fn_7100014e88: CAnimationSkeletonTransformer holds one at +0x28,
// CAnimationBlendSkeletonTransformer two at +0x60 and +0x98.
// UnkSkeletonTransformerMember_b49a1 (base/animation/UnkSkeletonTransformerMember_b49a1.h) is another view, with the
// constructors and the assignment.
struct UnkBlock_7100014e88 {
    alignas(8) u8 data[0x38];

    ~UnkBlock_7100014e88() { fn_7100014e88(this); }
};
