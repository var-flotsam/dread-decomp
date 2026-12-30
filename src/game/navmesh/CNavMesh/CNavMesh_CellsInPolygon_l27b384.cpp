// navmesh::CNavMesh: collects the ids of the cells that pass the flags and touch a polygon (or, with `all`, lie
// inside it), through the mesh's box tree when it has one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/math/CVector.h"
#include "game/UnkNavMeshCell.h"
#include "game/UnkNavVertex_l27b144.h"
#include "game/UnkPolygonVertexArray.h"
#include "game/UnkTU108.h"
#include "game/UnkTU367.h"
#include "game/UnkXformNode.h"
#include "game/navmesh/SideCountOf.h"
#include "game/navmesh/UnkNavMeshCell_0x70.h"
#include "types.h"

struct UnkBox_l27b384 {
    f32 min_x;
    f32 min_y;
    f32 max_x;
    f32 max_y;
};

// A polygon: its vertex array, then the cached length, flags, bounds and winding state.
struct UnkPolygon_l27b384 {
    UnkPolygonVertexArray vertices;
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
    bool Contains(UnkNavVertex_l27b144& point) {
        return fn_7100116de0(reinterpret_cast<UnkEntry*>(this), &point, 0, 1, 7.0710678f);
    }
};
static_assert(sizeof(UnkPolygon_l27b384) == 0x48, "UnkPolygon_l27b384 layout");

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
    UnkNavMeshCell_0x70* cells;  // +0x290
    u32 cell_count;                 // +0x298
    u8 pad_0x29c[0x1c];
    UnkNavVertex_l27b144* vertices;  // +0x2b8
    u8 pad_0x2c0[0x140];
    UnkNavTree_l27b384 tree;  // +0x400

    const UnkNavVertex_l27b144& GetVertex(u16 index) const { return vertices[index]; }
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
        UnkNavMeshCell_0x70* cell = &mesh->cells[i];
        if (!fn_71002af6fc(reinterpret_cast<UnkRegion_710027a41c*>(cell), flags))
            continue;

        // With `all`, every corner and their centroid must pass; without, one corner is enough.
        bool accepted = all;
        base::math::CVector2D sum = {0.0f, 0.0f};
        for (u8 side = 0; side < SideCountOf(cell); ++side) {
            UnkNavMeshSidePair pair = fn_71002afe60(reinterpret_cast<UnkNavMeshCell*>(cell), &side);
            UnkNavVertex_l27b144 point = mesh->GetVertex(pair.a);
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
        if (accepted && all && SideCountOf(cell) != 0) {
            f32 count = SideCountOf(cell);
            sum.x /= count;
            sum.y /= count;
            accepted = polygon->Contains(reinterpret_cast<UnkNavVertex_l27b144&>(sum));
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
