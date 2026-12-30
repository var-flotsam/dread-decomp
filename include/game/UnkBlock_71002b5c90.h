#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkObject_0x100.h"
#include "game/UnkTU376.h"
#include "types.h"

// The block of an UnkObject_0x100 (game/UnkObject_0x100.h) with its assignment and the ids of two cells (0xffff for
// none). UnkObjectBlock_71002b57bc (game/UnkObjectBlock_71002b57bc.h) and UnkElement_71005499f8
// (game/UnkElement_71005499f8.h) are other views.
struct UnkBlock_71002b5c90 {
    u8 pad_0x0[2];
    u16 field_0x2;
    u8 pad_0x4[0x1e - 0x4];
    u16 field_0x1e;
    u8 pad_0x20[0x100 - 0x20];

    UnkBlock_71002b5c90() { fn_71002b57bc(Object()); }
    ~UnkBlock_71002b5c90() { fn_71002b6094(Object()); }
    UnkBlock_71002b5c90& operator=(const UnkBlock_71002b5c90& other) {
        fn_71002b5c90(Object(), other.Object());
        return *this;
    }
    UnkObject_0x100* Object() { return reinterpret_cast<UnkObject_0x100*>(this); }
    const UnkObject_0x100* Object() const { return reinterpret_cast<const UnkObject_0x100*>(this); }
};
static_assert(sizeof(UnkBlock_71002b5c90) == 0x100, "layout");
