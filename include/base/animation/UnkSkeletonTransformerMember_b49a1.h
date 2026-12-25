#pragma once

// The 0x38-byte object a skeleton transformer holds at +0x28 (built by fn_7100014d94, copied by
// fn_7100014dfc, assigned by fn_7100014e5c, destroyed by fn_7100014e88); the bone filter of unit 143
// holds one at +0x38. fn_71000152b8 fills it for a bone.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkTU23.h"
#include "types.h"

struct UnkSkeletonTransformerMember_b49a1 {
    alignas(8) u8 data[0x38];

    explicit UnkSkeletonTransformerMember_b49a1(u32 arg) { fn_7100014d94(this, arg); }
    UnkSkeletonTransformerMember_b49a1(const UnkSkeletonTransformerMember_b49a1& other) {
        fn_7100014dfc(this, &other);
    }
    UnkSkeletonTransformerMember_b49a1& operator=(const UnkSkeletonTransformerMember_b49a1& other) {
        fn_7100014e5c(this, &other);
        return *this;
    }
};
