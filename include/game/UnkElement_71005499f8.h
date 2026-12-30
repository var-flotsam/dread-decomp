#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkObject_0x100.h"
#include "game/UnkTU376.h"
#include "types.h"

// An element (0x100 bytes) of the vector fn_71005499f8 grows.
struct UnkElement_71005499f8 {
    u64 unk_0x0[0x20];

    UnkElement_71005499f8() { fn_71002b57bc(reinterpret_cast<UnkObject_0x100*>(this)); }
    UnkElement_71005499f8(const UnkElement_71005499f8& o) {
        fn_71002b58c0(reinterpret_cast<UnkObject_0x100*>(this), reinterpret_cast<const UnkObject_0x100*>(&o));
    }
    UnkElement_71005499f8(UnkElement_71005499f8&& o) {
        fn_71002b58c0(reinterpret_cast<UnkObject_0x100*>(this), reinterpret_cast<const UnkObject_0x100*>(&o));
    }
    ~UnkElement_71005499f8() { fn_71002b6094(reinterpret_cast<UnkObject_0x100*>(this)); }
};
static_assert(sizeof(UnkElement_71005499f8) == 0x100, "UnkElement_71005499f8 layout");
