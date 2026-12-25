#pragma once

// UnkTU365: an outline whose edges are linked to the edges of other outlines.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkVtableList.h"
#include "base/global/CRntVector.h"
#include "game/UnkTileOutline.h"
#include "types.h"

extern char g_unk_7101a20f00[];

struct UnkOutlineEntry_l2a28f4;

// The edge across an outline's edge: its outline and index.
struct UnkEdgeLink_l2a28f4 {
    UnkOutlineEntry_l2a28f4* entry = nullptr;  // 0x0
    u32 index = 0;                             // 0x8
    UnkEdgeLink_l2a28f4* next = nullptr;       // 0x10
};

using UnkEdgeLinks_l2a28f4 = base::UnkVtableList<UnkEdgeLink_l2a28f4>;

// An outline with the link of each of its edges.
struct UnkOutlineEntry_l2a28f4 {
    UnkTileOutline outline;      // 0x0
    UnkEdgeLinks_l2a28f4 links;  // 0x48
    s32 field_0x78;

    UnkOutlineEntry_l2a28f4() {
        links.vtable = g_unk_7101a20f00 + 0x10;
        links.count = 0;
        links.head = nullptr;
        links.tail = nullptr;
        links.allocator = GetDefaultAllocator();
        links.flags = 0x13;
        field_0x78 = -1;
    }
    ~UnkOutlineEntry_l2a28f4() {
        links.vtable = g_unk_7101a20f00 + 0x10;
        links.Clear();
    }
};
static_assert(sizeof(UnkOutlineEntry_l2a28f4) == 0x80, "UnkOutlineEntry_l2a28f4 layout");
