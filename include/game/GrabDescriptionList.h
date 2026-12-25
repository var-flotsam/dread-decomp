#pragma once

// The list of grabs CCharClassGrabComponent reads from its file (the name is inferred: no RTTI, reflected type or
// string names it): a singly linked list with its own virtual table (the original's object at 0x7101a6f558), laid out as
// the start of base::global::CPooledList, without the pool of nodes. fn_71007906cc empties and fills it; each node
// is a GrabDescription and then the next node (+0x88), allocated with `flags`.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "game/GrabDescription.h"
#include "types.h"

class GrabDescriptionList {
public:
    struct Node {
        GrabDescription value;
        Node* next;
    };

    virtual ~GrabDescriptionList();

    u32 count;                    // 0x8
    Node* head;                   // 0x10
    Node* tail;                   // 0x18
    base::IAllocator* allocator;  // 0x20
    u32 flags;                    // 0x28
};
static_assert(sizeof(GrabDescriptionList) == 0x30, "GrabDescriptionList layout");
