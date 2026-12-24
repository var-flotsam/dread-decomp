#pragma once

// A set of bits passed by value. Its copy constructor makes a caller pass the address of a copy, which is
// what the original's callers do. UnkMaskOf<Tag> is a kind's empty set and its full set (nine bits), each a
// static built on first use. The music manager takes two to stop music (fn_7100fd7b44, fn_7100fd7c3c,
// fn_7100fd82dc): the stack modes to apply (1 << PLAY_NEXT, CLEAR_STACK or REMOVE_MUSIC_FROM_STACK, often
// two at once) and what they apply to, a bit for each of the nine names fn_7101097578 numbers (NONE, LOWEST,
// ENVIRONMENT to LOADING). Names are placeholders.
#include "types.h"

struct UnkMask {
    u32 bits;
    UnkMask() : bits(0) {}
    UnkMask(u32 b) : bits(b) {}
    UnkMask(const UnkMask& o) : bits(o.bits) {}
};

template <class T>
struct UnkMaskOf {
    static const UnkMask& None() {
        static UnkMask s;
        return s;
    }
    static const UnkMask& All() {
        static UnkMask s(~None().bits & 0x1ff);
        return s;
    }
};
struct UnkSubAreaMaskTag;
struct UnkMusicMaskTag;  // the music manager's mask (its full set is g_unk_71726c4080)
