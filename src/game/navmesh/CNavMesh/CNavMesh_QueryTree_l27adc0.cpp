// navmesh::CNavMesh: walks a flat box tree and collects the cells whose boxes overlap a query box
// and that pass the query's filters.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkTU367.h"
#include "game/navmesh/CNavMesh.h"
#include "types.h"

struct UnkNavMesh;
struct UnkNavMeshCell;
struct UnkNavBoxA710;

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

template <bool Sorted>
static inline void Visit(UnkNavCellQuery* query, s32 leaf) {
    UnkNavCellSlot* cell = &reinterpret_cast<UnkNavMeshCells*>(query->mesh)->cells[leaf & 0xffff];
    if (fn_71002af6fc(reinterpret_cast<UnkRegion_710027a41c*>(cell), query->flags) &&
        fn_710027a710(query->mesh, reinterpret_cast<const UnkNavBoxA710*>(query),
                      reinterpret_cast<UnkNavMeshCell*>(cell), query->all)) {
        UnkNavCellList* list = query->result;
        list->cells[list->count] = leaf;
        ++list->count;
    }
}

static inline void Walk(const UnkNavTree* tree, const UnkNavQueryBox* box, UnkNavCellQuery* query, bool sorted) {
    const u32 count = tree->count;
    for (u32 i = 0; i < count;) {
        if (box->max_x >= tree->nodes[i].min_x && box->min_x <= tree->nodes[i].max_x &&
            box->max_y >= tree->nodes[i].min_y && box->min_y <= tree->nodes[i].max_y) {
            if (tree->nodes[i].next < 0) {
                // The two visits are the same: the flag has no effect here.
                if (sorted)
                    Visit<true>(query, tree->nodes[i].next);
                else
                    Visit<false>(query, tree->nodes[i].next);
            }
            ++i;
        } else {
            i = tree->nodes[i].next >= 0 ? tree->nodes[i].next : i + 1;
        }
    }
}

void fn_710027adc0(const UnkNavTree* tree, const UnkNavQueryBox* box, UnkNavCellQuery* query, bool sorted) {
    Walk(tree, box, query, sorted);
}
