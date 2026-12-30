#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkNodeOwner.h"
#include "base/UnkVtableList.h"
#include "base/global/CStrId.h"
#include "types.h"

// Another view of CCharClassGrabComponent (reflected/CCharClassGrabComponent.h).
struct UnkCharClassGrabComponent_7100790da8 {
    void** vtable;
    u8 pad_0x8[0x50];
    base::UnkVtableList<UnkListNode<0x88>> list;  // 0x58
    base::global::StringPoolEntry* id;            // 0x88, a CStrId
};
static_assert(__builtin_offsetof(UnkCharClassGrabComponent_7100790da8, id) == 0x88, "layout");
