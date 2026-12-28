// navmesh::CNavMesh: collects the ids of the cells that pass the flags and touch a polygon (or, with `all`, lie
// inside it), through the mesh's box tree when it has one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "game/UnkNavMeshCell.h"
#include "game/UnkTU108.h"
#include "game/UnkTU367.h"
#include "game/UnkXformNode.h"
#include "types.h"

struct UnkNavPoint_l27b384 {
    f32 x;
    f32 y;

    UnkNavPoint_l27b384() : x(0.0f), y(0.0f) {}
    UnkNavPoint_l27b384(const UnkNavPoint_l27b384& other) : x(other.x), y(other.y) {}
};

// base::global::CRntVector<base::math::Vector3>'s layout with plain members, so the polygon's copy constructor
// leaves it to fn_710011d8b4.
struct UnkVertexArray_l27b384 {
    base::math::Vector3* data;
    u32 count;
    u32 capacity;
    u32 step;
    bool field_0x14;
    u32 flags;
    base::IAllocator* allocator;

    UnkVertexArray_l27b384() {}
    void Free() {
        if (data) {
            count = 0;
            allocator->Free(data);
            capacity = 0;
        }
    }
};

struct UnkBox_l27b384 {
    f32 min_x;
    f32 min_y;
    f32 max_x;
    f32 max_y;
};

// A polygon: its vertex array, then the cached length, flags, bounds and winding state.
struct UnkPolygon_l27b384 {
    UnkVertexArray_l27b384 vertices;
    f32 field_0x28;
    bool closed;  // 0x2c
    bool dirty;   // 0x2d: the bounds are stale
    u8 pad_0x2e[2];
    UnkBox_l27b384 bounds;  // 0x30
    u32 state;              // 0x40
    u32 pad_0x44;

    // Copies other's vertices; the bounds are recomputed on next use.
    UnkPolygon_l27b384(const UnkPolygon_l27b384& other) {
        fn_710011d8b4(reinterpret_cast<UnkPart0*>(&vertices), reinterpret_cast<const UnkPart0*>(&other.vertices));
        field_0x28 = other.field_0x28;
        closed = other.closed;
        dirty = true;
        bounds.min_x = 3.402823466e+38f;
        bounds.min_y = 3.402823466e+38f;
        bounds.max_x = -3.402823466e+38f;
        bounds.max_y = -3.402823466e+38f;
        state = other.state;
    }
    ~UnkPolygon_l27b384() { vertices.Free(); }

    const UnkBox_l27b384& Bounds() {
        if (dirty)
            fn_7100119b88(reinterpret_cast<UnkPolygon2D*>(this));
        return bounds;
    }
    // Whether the point is inside, or near enough to the outline.
    bool Contains(UnkNavPoint_l27b384& point) {
        return fn_7100116de0(reinterpret_cast<UnkEntry*>(this), &point, 0, 1, 7.0710678f);
    }
};
static_assert(sizeof(UnkPolygon_l27b384) == 0x48, "UnkPolygon_l27b384 layout");

// A cell record (0x70 bytes).
struct UnkNavCellSlot_l27b384 {
    u8 pad_0x0[0x10];
    u32 side_count;  // +0x10, only the low byte counts
    u8 pad_0x14[0x5c];

    u8 SideCount() const { return side_count; }
};
static_assert(sizeof(UnkNavCellSlot_l27b384) == 0x70, "UnkNavCellSlot_l27b384 size");

// A node of the tree: its box, then either the index of the node after its subtree (>= 0) or,
// for a leaf, a cell index with the top bit set.
struct UnkNavTreeNode_l27b384 {
    UnkBox_l27b384 box;
    s32 next;
};

struct UnkNavTree_l27b384 {
    UnkNavTreeNode_l27b384* nodes;
    u32 count;

    // Hands the visitor each leaf whose box overlaps `box`, until it answers false.
    template <class Visitor>
    void Walk(const UnkBox_l27b384& box, Visitor& visitor) const {
        const u32 n = count;
        for (u32 i = 0; i < n;) {
            const UnkNavTreeNode_l27b384& node = nodes[i];
            if (box.max_x >= node.box.min_x && box.min_x <= node.box.max_x && box.max_y >= node.box.min_y &&
                box.min_y <= node.box.max_y) {
                if (node.next < 0 && !visitor.Visit(node))
                    return;
                ++i;
            } else {
                i = node.next >= 0 ? node.next : i + 1;
            }
        }
    }
};

struct UnkNavMesh_l27b384 {
    u8 pad_0x0[0x290];
    UnkNavCellSlot_l27b384* cells;  // +0x290
    u32 cell_count;                 // +0x298
    u8 pad_0x29c[0x1c];
    UnkNavPoint_l27b384* vertices;  // +0x2b8
    u8 pad_0x2c0[0x140];
    UnkNavTree_l27b384 tree;  // +0x400

    const UnkNavPoint_l27b384& GetVertex(u16 index) const { return vertices[index]; }
};
static_assert(__builtin_offsetof(UnkNavMesh_l27b384, tree) == 0x400, "UnkNavMesh_l27b384 layout");

struct UnkNavCellQuery_l28055c;
struct UnkNavCandidate_l28055c;
bool fn_710028055c(UnkNavCellQuery_l28055c* self, UnkNavCandidate_l28055c* candidate);

// The same query as a visitor of the tree's leaves, with a polygon of its own.
struct UnkPolygonQuery_l27b384 {
    UnkPolygon_l27b384 polygon;
    bool all;                               // +0x48
    u32 flags;                              // +0x4c
    UnkNavMesh_l27b384* mesh;               // +0x50
    base::global::CRntVector<u16>* result;  // +0x58

    bool Visit(const UnkNavTreeNode_l27b384& leaf) {
        return fn_710028055c(
            reinterpret_cast<UnkNavCellQuery_l28055c*>(this),
            reinterpret_cast<UnkNavCandidate_l28055c*>(const_cast<UnkNavTreeNode_l27b384*>(&leaf)));
    }
};

// Collects the cells through the mesh's tree.
static inline void QueryTree_l27b384(UnkNavMesh_l27b384* mesh, UnkPolygon_l27b384* polygon, u32 flags, bool all,
                                     base::global::CRntVector<u16>* result) {
    UnkPolygonQuery_l27b384 query = {*polygon, all, flags, mesh, result};
    mesh->tree.Walk(polygon->Bounds(), query);
}

// Collects them by testing every cell.
static inline void QueryCells_l27b384(UnkNavMesh_l27b384* mesh, UnkPolygon_l27b384* polygon, u32 flags, bool all,
                                      base::global::CRntVector<u16>* result) {
    for (u16 i = 0; i < mesh->cell_count; ++i) {
        UnkNavCellSlot_l27b384* cell = &mesh->cells[i];
        if (!fn_71002af6fc(reinterpret_cast<UnkRegion_710027a41c*>(cell), flags))
            continue;

        // With `all`, every corner and their centroid must pass; without, one corner is enough.
        bool accepted = all;
        UnkNavPoint_l27b384 sum;
        for (u8 side = 0; side < cell->SideCount(); ++side) {
            UnkNavMeshSidePair pair = fn_71002afe60(reinterpret_cast<UnkNavMeshCell*>(cell), &side);
            UnkNavPoint_l27b384 point = mesh->GetVertex(pair.a);
            if (all) {
                sum.x += point.x;
                sum.y += point.y;
                if (!polygon->Contains(point)) {
                    accepted = false;
                    break;
                }
            } else if (polygon->Contains(point)) {
                accepted = true;
                break;
            }
        }
        if (accepted && all && cell->SideCount() != 0) {
            f32 count = cell->SideCount();
            sum.x /= count;
            sum.y /= count;
            accepted = polygon->Contains(sum);
        }
        if (accepted)
            result->PushBack(i);
    }
}

bool fn_710027b384(UnkNavMesh_l27b384* mesh, UnkPolygon_l27b384* polygon, u32 flags, bool all,
                   base::global::CRntVector<u16>* result) {
    result->count = 0;
    if (mesh->tree.count != 0)
        QueryTree_l27b384(mesh, polygon, flags, all, result);
    else
        QueryCells_l27b384(mesh, polygon, flags, all, result);
    return result->count != 0;
}
