// navmesh::CNavMeshGenerator's unit (tools/tu_map.py unit 365): fills the mesh's cells from the generator's
// polygons, a cell a polygon and an edge a side; first into a mesh of its own, around which the default
// allocator's free size and allocation count are read (no one uses them), then into the caller's.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/UnkNoArg.h"
#include "base/global/CRntVector.h"
#include "base/math/CVectorOps.h"
#include "base/math/UnkSegment2D.h"
#include "base/spatial/UnkPolygon2D.h"
#include "game/UnkNavEdgeRecord.h"
#include "game/UnkNavMeshCell.h"
#include "game/UnkPolygonEdges.h"
#include "game/UnkTU365.h"
#include "game/UnkTU367.h"
#include "game/navmesh/CNavMesh.h"
#include "types.h"

using base::math::CVector2D;

struct UnkGenerator_l2a18ac;
struct UnkNavGenerator_l2a2160;
struct UnkNavLinkRules_l29b5dc;
struct UnkNavMesh47f8;
struct UnkNavMesh_l274b48;
struct UnkNavPointOwner_l2a2160;
struct UnkNavPoint_l2a2160;
struct UnkRecordArray_b0228;
struct UnkRecord_b0228;

// No cell and no side: what an edge at the border of the mesh is joined to.
__attribute__((visibility("hidden"))) extern const u16 g_unk_7101648cdc;
__attribute__((visibility("hidden"))) extern const u8 g_unk_7101648cde;

void fn_71002747f8(UnkNavMesh47f8* self);
void fn_71002a1ff8(UnkRecordArray_b0228* self, const UnkRecord_b0228* value);
u32 fn_71002a2160(UnkNavGenerator_l2a2160* self, const UnkNavPoint_l2a2160* point, UnkNavPointOwner_l2a2160* owner);
void fn_71002af970(UnkNavMeshCell* cell, const u16& vertex);
void fn_71002afa48(UnkNavMeshCell* cell, const u8& index, const u16& neighbour, const u8& field_0x4, f32 value,
                   const CVector2D& point);
void fn_710029e710(UnkNavGenerator_ovb0229* self, UnkNavMesh* mesh);
void fn_71002a18ac(void* self, UnkGenerator_l2a18ac* generator);
void fn_710029b5dc(UnkNoArg, UnkNavLinkRules_l29b5dc* out);

struct UnkPolygon_l29958c;

// The polygon an edge is joined to, and that polygon's edge; one per edge, in order.
struct UnkEdgeLink_l29958c {
    UnkPolygon_l29958c* polygon;
    u32 edge;
    UnkEdgeLink_l29958c* next;  // 0x10
};

struct UnkPolygon_l29958c {
    UnkPolygonVertex* vertices;
    u32 count;
    u8 pad_0xc[0x4c];
    UnkEdgeLink_l29958c* links;  // 0x58
    u8 pad_0x60[0x18];
    u32 cell;  // 0x78, the place of its cell in the mesh

    // Finds the link of edge `index`; false when there is none.
    bool FindLink(u32 index, const UnkEdgeLink_l29958c*& out) const {
        u32 i = 0;
        for (const UnkEdgeLink_l29958c* link = links; link; link = link->next, ++i) {
            if (i == index) {
                out = link;
                return true;
            }
        }
        return false;
    }
    const UnkPolygon2D* Polygon() const { return reinterpret_cast<const UnkPolygon2D*>(this); }
};
static_assert(__builtin_offsetof(UnkPolygon_l29958c, links) == 0x58, "layout");
static_assert(__builtin_offsetof(UnkPolygon_l29958c, cell) == 0x78, "layout");

struct UnkPolygonNode_l29958c {
    UnkPolygon_l29958c* value;
    UnkPolygonNode_l29958c* next;  // 0x8
};

struct UnkGenerator_l29958c {
    u8 pad_0x0[0x20];
    UnkPolygonNode_l29958c* polygons;  // 0x20
};

// A cell of the mesh (UnkNavMeshCell), built and destroyed out of line.
struct UnkMesh_l29958c;
struct UnkCell_l29958c {
    u16 id;
    base::global::CRntVector<u16> vertices;  // 0x8
    UnkNavEdgeVector edges;                  // 0x30
    UnkMesh_l29958c* mesh;                       // 0x58
    u8 pad_0x60[0x10];

    UnkNavMeshCell* Cell() { return reinterpret_cast<UnkNavMeshCell*>(this); }
};
static_assert(sizeof(UnkCell_l29958c) == 0x70, "layout");

struct UnkNewCell_l29958c {
    alignas(8) u8 storage[sizeof(UnkCell_l29958c)];

    UnkNewCell_l29958c() { fn_71002af630(reinterpret_cast<UnkNavMeshCell*>(storage)); }
    ~UnkNewCell_l29958c() { fn_71002af6a0(reinterpret_cast<UnkNavMeshCell*>(storage)); }
};

struct UnkCells_l29958c {
    UnkCell_l29958c* data;
    u32 count;
    u32 capacity;
    u32 step;
    bool grow_on_access;

    UnkCell_l29958c* begin() { return data; }
    UnkCell_l29958c* end() { return data + count; }

    void Reserve(u32 n) {
        fn_7100279600(reinterpret_cast<base::global::CRntVector<UnkNavLoadCell>*>(this), n);
    }
    void Add(const UnkNewCell_l29958c& cell) {
        fn_71002a1ff8(reinterpret_cast<UnkRecordArray_b0228*>(this), reinterpret_cast<const UnkRecord_b0228*>(&cell));
    }
    // Grows the array to cover `index`.
    inline void GrowTo(u32 index) {
        u32 grown = capacity;
        if (grown <= index && step != 0)
            grown = (index / step + 1) * step;
        Reserve(grown);
        u32 n = index + 1;
        Reserve(n);
        for (u32 i = count; i < n; ++i)
            fn_71002af630(data[i].Cell());
        count = n;
    }
    // The cell at `index`, growing a growable array to cover it first.
    inline UnkCell_l29958c& At(u32 index) {
        if (grow_on_access && count <= index)
            GrowTo(index);
        return data[index];
    }
    inline UnkCell_l29958c& Last() {
        u32 index = count - 1;
        if (count <= index && grow_on_access)
            GrowTo(index);
        return data[index];
    }
};

struct UnkMesh_l29958c {
    u8 pad_0x0[0x290];
    UnkCells_l29958c cells;  // 0x290
};

// A mesh on the stack.
struct UnkScratchMesh_l29958c {
    alignas(8) u8 storage[0x428];

    UnkScratchMesh_l29958c() { fn_71002747f8(reinterpret_cast<UnkNavMesh47f8*>(storage)); }
    ~UnkScratchMesh_l29958c() { fn_7100274b48(reinterpret_cast<UnkNavMesh_l274b48*>(storage)); }

    UnkMesh_l29958c* Mesh() { return reinterpret_cast<UnkMesh_l29958c*>(storage); }
};

// The place of `point` among the mesh's points, added when it is new. fn_71002a2160 never reads its first
// argument, and the original leaves its register as it was.
static inline u16 PointIndex_l29958c(const CVector2D& point, UnkMesh_l29958c* mesh) {
    return reinterpret_cast<u32 (*)(UnkNoArg, const CVector2D*, UnkMesh_l29958c*)>(fn_71002a2160)(UnkNoArg(), &point, mesh);
}

// The unit direction of an edge; a zero-length one stays zero.
static inline CVector2D Direction_l29958c(const UnkSegment2D& edge) {
    CVector2D direction = edge.end - edge.start;
    f32 length = Length(direction);
    if (length != 0.0f)
        direction = direction * (1.0f / length);
    return direction;
}

void fn_710029958c(UnkNavGenerator_ovb0229* self_, UnkMesh_l29958c& mesh) {
    auto* self = reinterpret_cast<UnkGenerator_l29958c*>(self_);
    auto* opaque = reinterpret_cast<UnkNavMesh*>(&mesh);
    fn_7100274df0(reinterpret_cast<UnkNavMesh_l274b48*>(&mesh));
    u32 cell_index = 0;
    for (UnkPolygonNode_l29958c* node = self->polygons; node; node = node->next)
        node->value->cell = cell_index++;

    base::IAllocator* allocator = GetDefaultAllocator();
    allocator->GetFreeSize();
    allocator->GetAllocationCount();
    {
        // The cells take their numbers from the caller's mesh, still empty.
        UnkScratchMesh_l29958c storage;
        UnkMesh_l29958c& scratch = *storage.Mesh();
        for (UnkPolygonNode_l29958c* node = self->polygons; node; node = node->next) {
            scratch.cells.Add(UnkNewCell_l29958c());
            UnkCell_l29958c* cell = &scratch.cells.Last();
            cell->mesh = &mesh;
            cell->id = mesh.cells.count - 1;
            const UnkPolygon_l29958c* polygon = node->value;
            cell->edges.Reserve(polygon->count);
            for (u32 i = 0; i < polygon->count; ++i) {
                UnkSegment2D edge = polygon_edges::EdgeAt(polygon->Polygon(), i);
                u16 vertex = PointIndex_l29958c(edge.start, &scratch);
                fn_71002af970(cell->Cell(), vertex);
                const UnkEdgeLink_l29958c* link;
                if (polygon->FindLink(i, link) && link->polygon)
                    fn_71002afa48(cell->Cell(), static_cast<u8>(i), static_cast<u16>(link->polygon->cell),
                                  static_cast<u8>(link->edge), fn_7100125fbc(&edge), Direction_l29958c(edge));
                else
                    fn_71002afa48(cell->Cell(), static_cast<u8>(i), g_unk_7101648cdc, g_unk_7101648cde,
                                  fn_7100125fbc(&edge), Direction_l29958c(edge));
            }
        }
        allocator->GetFreeSize();
        allocator->GetAllocationCount();
    }
    allocator->GetAllocationCount();
    allocator->GetFreeSize();
    for (UnkPolygonNode_l29958c* node = self->polygons; node; node = node->next) {
        mesh.cells.Add(UnkNewCell_l29958c());
        UnkCell_l29958c* cell = &mesh.cells.Last();
        cell->mesh = &mesh;
        cell->id = mesh.cells.count - 1;
        const UnkPolygon_l29958c* polygon = node->value;
        cell->edges.Reserve(polygon->count);
        for (u32 i = 0; i < polygon->count; ++i) {
            UnkSegment2D edge = polygon_edges::EdgeAt(polygon->Polygon(), i);
            u16 vertex = PointIndex_l29958c(edge.start, &mesh);
            fn_71002af970(cell->Cell(), vertex);
            const UnkEdgeLink_l29958c* link;
            if (polygon->FindLink(i, link) && link->polygon)
                fn_71002afa48(cell->Cell(), static_cast<u8>(i), static_cast<u16>(link->polygon->cell),
                              static_cast<u8>(link->edge), fn_7100125fbc(&edge), Direction_l29958c(edge));
            else
                fn_71002afa48(cell->Cell(), static_cast<u8>(i), g_unk_7101648cdc, g_unk_7101648cde,
                              fn_7100125fbc(&edge), Direction_l29958c(edge));
        }
    }

    // Read the ends of every side that can be crossed, and of the side across it.
    for (UnkCell_l29958c* cell = mesh.cells.begin(); cell != mesh.cells.end(); ++cell) {
        for (u8 side = 0; side < cell->Cell()->field_0x10; ++side) {
            // Nothing reads the pair; the original's frame has a place for it.
            UnkNavMeshSidePair ends = fn_71002afe60(cell->Cell(), &side);
            UnkNavMeshEdge* edge = fn_71002afbe4(cell->Cell(), &side);
            if (fn_71002afcd8(cell->Cell(), edge, 1)) {
                fn_71002afe60(mesh.cells.At(edge->field_0x2).Cell(), edge->pad_0x4);
            }
        }
    }

    fn_710029e710(self_, opaque);
    reinterpret_cast<void (*)(UnkNoArg, UnkNavMesh*)>(fn_71002a18ac)(UnkNoArg(), opaque);
    fn_710029b5dc(UnkNoArg(), reinterpret_cast<UnkNavLinkRules_l29b5dc*>(&mesh));
}
