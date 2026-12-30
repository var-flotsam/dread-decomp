#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "game/UnkObject_0x100.h"
#include "game/UnkTU376.h"
#include "types.h"

// The block of an UnkObject_0x100: fn_71002b57bc builds it, fn_71002b6094 destroys it.
struct UnkObjectBlock_71002b57bc {
    u8 pad_0x0[0x38];
    base::global::StringPoolEntry* field_0x38;
    u8 pad_0x40[0xc0];

    UnkObjectBlock_71002b57bc() { fn_71002b57bc(Object()); }
    ~UnkObjectBlock_71002b57bc() { fn_71002b6094(Object()); }
    UnkObject_0x100* Object() { return reinterpret_cast<UnkObject_0x100*>(this); }
};
static_assert(sizeof(UnkObjectBlock_71002b57bc) == 0x100, "UnkObjectBlock_71002b57bc layout");
