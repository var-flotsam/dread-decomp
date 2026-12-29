#pragma once

// A region of the scenario as navmesh::CNavMeshGenerator's unit (tools/tu_map.py unit 365) builds it.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkVtableList.h"
#include "base/global/CRntVector.h"
#include "base/spatial/UnkPolygon2D.h"
#include "game/UnkTU109.h"
#include "game/UnkTU365.h"
#include "game/UnkTU365_Lists.h"
#include "game/UnkTileOutlineList.h"
#include "types.h"

// An outline set as a member of a region.
struct UnkRegionOutlines_l29668c {
    UnkTileOutlineList list;

    ~UnkRegionOutlines_l29668c() { fn_7100123fb0(&list); }
};

struct UnkCornerNode_l29668c {
    u8 pad_0x0[0x18];
    UnkCornerNode_l29668c* next;  // 0x18
};

struct UnkPolygonNode_l297cd8 {
    UnkPolygon2D* value;
    UnkPolygonNode_l297cd8* next;  // 0x8
};

// The lists of a region: each destructor stores its list's vtable and frees the nodes. The list of corners
// has its flags before its allocator.
struct UnkCornerList_l29668c {
    void* vtable;
    u32 count;
    UnkCornerNode_l29668c* head;  // 0x10
    UnkCornerNode_l29668c* tail;
    u32 flags;                      // 0x20
    base::IAllocator* allocator;  // 0x28

    ~UnkCornerList_l29668c() {
        vtable = g_unk_7101a20f48 + 0x10;
        for (UnkCornerNode_l29668c* node = head; node;) {
            UnkCornerNode_l29668c* next = node->next;
            allocator->Free(node);
            node = next;
        }
        count = 0;
        head = nullptr;
        tail = nullptr;
    }
};
struct UnkDiagonalList_l29668c : base::UnkVtableList<UnkNode30_l291390> {
    ~UnkDiagonalList_l29668c() {
        vtable = g_unk_7101a20f68 + 0x10;
        Clear();
    }
};
struct UnkRegionPolygons_l29668c : base::UnkVtableList<UnkPolygonNode_l297cd8> {
    ~UnkRegionPolygons_l29668c() {
        vtable = g_unk_7101a20f88 + 0x10;
        Clear();
    }
};

// A region of the scenario: its outlines and what the passes make of them.
struct UnkRegion_l29668c {
    UnkRegionOutlines_l29668c outline;
    UnkCollisionObject* collider;        // 0x40
    UnkCornerList_l29668c corners;       // 0x48
    UnkDiagonalList_l29668c diagonals;   // 0x78
    UnkRegionOutlines_l29668c holes;     // 0xa8
    UnkRegionPolygons_l29668c polygons;  // 0xe8
    UnkRegionOutlines_l29668c merged;    // 0x118
};
static_assert(sizeof(UnkRegion_l29668c) == 0x158, "layout");
