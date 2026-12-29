#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/navmesh/SNavMeshPath.h"

// A link into a list (the links of src/game/navmesh/SNavMeshPath/fn_71002ad978.cpp): unlinked and
// cleared on destruction. UnkJoinedList_l8d1604 (game/UnkDoorLife_l8d1604.h) is the same link without a
// destructor.
struct UnkNavListLink {
    UnkLinkList* list;
    void* field_0x8;
    void* field_0x10;

    ~UnkNavListLink() {
        if (list) {
            fn_71002aeb9c(list, &list);
            list = nullptr;
        }
        field_0x10 = nullptr;
        field_0x8 = nullptr;
    }
};
static_assert(sizeof(UnkNavListLink) == 0x18, "UnkNavListLink layout");
