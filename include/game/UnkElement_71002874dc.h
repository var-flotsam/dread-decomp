#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkEmptyDtorElem.h"
#include "types.h"

// An array element of 4 bytes, copied as one word and destroyed by fn_71002874dc. UnkElem (game/UnkElem.h) has the
// same layout and destructor and is moved bytewise; UnkIdKindKey (base/UnkIdKindKey.h) is another 4-byte type that
// fn_71002874dc destroys.
struct UnkElement_71002874dc {
    u32 field_0x0;

    UnkElement_71002874dc(const UnkElement_71002874dc& o) { field_0x0 = o.field_0x0; }
    ~UnkElement_71002874dc() { fn_71002874dc(this); }
};
