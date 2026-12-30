#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "types.h"

// animtree::CAnimTreeElementDef's layout with a user-written assignment, which copies the id and not the first
// word, as fn_71002e1dc0 does. reflected/animtree/CAnimTreeElementDef.h has the class with its virtual functions.
struct UnkAnimTreeElementDef_71002e1dc0 {
    u64 field_0x0;
    base::global::CStrId sName;

    UnkAnimTreeElementDef_71002e1dc0& operator=(const UnkAnimTreeElementDef_71002e1dc0& other) {
        sName = other.sName;
        return *this;
    }
};
