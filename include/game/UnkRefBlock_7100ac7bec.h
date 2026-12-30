#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game_s2/UnkRefPtr.h"
#include "types.h"

// The 0x18-byte element fn_7100ac7bec and fn_7100ece654 append: a counted reference, a word, and two more words copied
// in as one value. WeaponHit (game/WeaponHit.h) is another view of one.
struct UnkRefBlock_7100ac7bec {
    struct Pair {
        s32 field_0x0 = -0x7fffffff - 1;
        f32 field_0x4 = 3.40282347e+38f;
    };

    UnkRefPtr ref;
    s32 field_0x8;
    Pair field_0xc;

    UnkRefBlock_7100ac7bec(const UnkRefPtr& ref, s32 b, const Pair& c) : ref(ref), field_0x8(b), field_0xc(c) {}
};
static_assert(sizeof(UnkRefBlock_7100ac7bec) == 0x18, "UnkRefBlock_7100ac7bec layout");
