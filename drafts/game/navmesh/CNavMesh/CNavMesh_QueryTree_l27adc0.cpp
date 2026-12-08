// navmesh::CNavMesh (tools/tu_map.py unit 355): walks a flat box tree and collects the cells whose
// boxes overlap a query box and that pass the query's filters. Names and layouts are placeholders.
#include "game/UnkTU367.h"
#include "types.h"

struct UnkNavMesh;
struct UnkNavMeshCell;
struct UnkNavBoxA710;
bool fn_710027a710(UnkNavMesh* navmesh, const UnkNavBoxA710* box, UnkNavMeshCell* cell, bool all);

// A node of the tree: its box, then either the index of the node after its subtree (>= 0) or,
// for a leaf, a cell index with the top bit set.
struct UnkNavTreeNode {
    f32 min_x;
    f32 min_y;
    f32 max_x;
    f32 max_y;
    s32 next;
};

struct UnkNavTree {
    UnkNavTreeNode* nodes;
    u32 count;
};

struct UnkNavQueryBox {
    f32 min_x;
    f32 min_y;
    f32 max_x;
    f32 max_y;
};

struct UnkNavCellSlot {
    u8 data[0x70];
};

struct UnkNavMeshCells {
    u8 pad_0x0[0x290];
    UnkNavCellSlot* cells;  // +0x290
};

struct UnkNavCellList {
    u32 count;
    u16 cells[1];
};

struct UnkNavCellQuery {
    UnkNavQueryBox box;
    bool all;
    u32 flags;
    UnkNavMesh* mesh;
    UnkNavCellList* result;
};
static_assert(__builtin_offsetof(UnkNavCellQuery, result) == 0x20, "UnkNavCellQuery layout");

static inline bool Overlaps(const UnkNavTreeNode& node, const UnkNavQueryBox* box) {
    return box->max_x >= node.min_x && box->min_x <= node.max_x && box->max_y >= node.min_y &&
           box->min_y <= node.max_y;
}

static inline void Visit(UnkNavCellQuery* query, s32 leaf) {
    UnkNavCellSlot* cell = &reinterpret_cast<UnkNavMeshCells*>(query->mesh)->cells[leaf & 0xffff];
    if (fn_71002af6fc(reinterpret_cast<UnkRegion_710027a41c*>(cell), query->flags) &&
        fn_710027a710(query->mesh, reinterpret_cast<const UnkNavBoxA710*>(query), reinterpret_cast<UnkNavMeshCell*>(cell),
                      query->all)) {
        UnkNavCellList* list = query->result;
        list->cells[list->count++] = leaf;
    }
}

static inline void Walk(UnkNavTree* tree, const UnkNavQueryBox* box, UnkNavCellQuery* query) {
    u32 count = tree->count;
    for (u32 i = 0; i < count;) {
        const UnkNavTreeNode& node = tree->nodes[i];
        if (!Overlaps(node, box)) {
            i = node.next >= 0 ? node.next : i + 1;
            continue;
        }
        if (node.next < 0)
            Visit(query, node.next);
        i++;
    }
}

void fn_710027adc0(UnkNavTree* tree, const UnkNavQueryBox* box, UnkNavCellQuery* query, bool sorted) {
    // The original splits on the flag into two identical walks.
    Walk(tree, box, query);
}
