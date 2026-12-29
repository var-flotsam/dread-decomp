#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "types.h"

struct UnkPickListSet {
    base::global::CRntVector<void*> lists[3];
    bool field_0x78;

    UnkPickListSet()
        : lists{base::global::CRntVector<void*>(0xf), base::global::CRntVector<void*>(0xf),
                base::global::CRntVector<void*>(0xf)} {
        field_0x78 = false;
    }
};

struct UnkPickLists {
    UnkPickListSet sets[2];
};
static_assert(sizeof(UnkPickListSet) == 0x80, "layout");
