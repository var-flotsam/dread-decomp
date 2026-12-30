#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "game_s2/UnkOwnedList.h"
#include "types.h"

// Another view of UnkBlock_71002edacc (game/UnkHolder_71002edacc.h), with its destructor: the object at +0x30 is
// released through its vtable slot 0x10, then the id at +0x8 is released.
struct UnkObject_71002ec674 {
    u64 field_0x0;
    base::global::CStrId field_0x8;
    u8 pad_0x10[0x20];
    UnkOwned* field_0x30;

    ~UnkObject_71002ec674() {
        UnkOwned* old = field_0x30;
        field_0x30 = nullptr;
        if (old)
            old->vf_0x10();
    }
};
static_assert(__builtin_offsetof(UnkObject_71002ec674, field_0x30) == 0x30, "UnkObject_71002ec674 layout");
