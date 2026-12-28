// navmesh::CNavMesh: the cells a box touches, or with `all` those it holds whole: flooded from the cell under the
// box's centre, or found through the mesh's box tree or, without one, by testing every cell's corners. When a
// search without `all` finds none, the cell under the centre is taken.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <algorithm>

#include "base/UnkCountedArray.h"
#include "base/math/CVector.h"
#include "game/UnkNavMeshCell.h"
#include "game/UnkNavMeshManager.h"
#include "game/UnkTU367.h"
#include "game/navmesh/CNavMesh.h"
#include "game/navmesh/UnkNavMeshIdList.h"
#include "types.h"

using base::math::CVector2D;

struct UnkNavBoxA710;
struct UnkNavTree;
struct UnkNavQueryBox;
struct UnkNavCellQuery;
void fn_710027adc0(const UnkNavTree* tree, const UnkNavQueryBox* box, UnkNavCellQuery* query, bool sorted);

struct UnkCellSlot_l27a92c {
    UnkNavMeshCell cell;
    u8 pad[0x70 - sizeof(UnkNavMeshCell)];
};
static_assert(sizeof(UnkCellSlot_l27a92c) == 0x70, "UnkCellSlot_l27a92c layout");

struct UnkMesh_l27a92c {
    u8 pad_0x0[0x290];
    UnkCellSlot_l27a92c* cells;  // 0x290
    u32 cell_count;              // 0x298
    u8 pad_0x29c[0x1c];
    CVector2D* vertices;  // 0x2b8
    u8 pad_0x2c0[0x140];
    void* tree_nodes;  // 0x400
    u32 tree_count;    // 0x408
};
static_assert(__builtin_offsetof(UnkMesh_l27a92c, tree_count) == 0x408, "UnkMesh_l27a92c layout");

// What the tree walk hands each cell it reaches (UnkNavCellQuery).
struct UnkTreeQuery_l27a92c {
    f32 min_x;
    f32 min_y;
    f32 max_x;
    f32 max_y;
    bool all;
    u32 flags;
    UnkNavMesh* mesh;
    void* result;

    UnkTreeQuery_l27a92c(const UnkNavMeshBox& box, bool all_, u32 flags_, UnkNavMesh* mesh_, void* result_)
        : min_x(box.min.x), min_y(box.min.y), max_x(box.max.x), max_y(box.max.y), all(all_), flags(flags_),
          mesh(mesh_), result(result_) {}
};

// An edge record: the cell on the other side and that cell's side (0xff: none).
struct UnkEdge_l27a92c {
    u8 index;
    u8 pad_0x1;
    u16 neighbour;
    u8 neighbour_side;
};

// A list of cell ids over byte storage.
template <u32 N>
struct UnkCellIds_l27a92c : base::UnkCountedArray<u16, N> {
    bool Contains(u16 id) { return std::find(this->begin(), this->end(), id) != this->end(); }
    void Push(const u16& id) {
        u32 last = this->count;
        this->begin()[last] = id;
        this->count = last + 1;
    }
    u16 Pop() {
        u16 id = this->begin()[this->count - 1];
        --this->count;
        return id;
    }
};

// The number of sides of a cell: the header's byte is the low byte of a word.
static inline u8 SideCount_710027a92c(const UnkNavMeshCell* cell) {
    return (u8)*reinterpret_cast<const u32*>(&cell->field_0x10);
}

static inline CVector2D Centre_710027a92c(const UnkNavMeshBox* box) {
    return CVector2D{(box->min.x + box->max.x) * 0.5f, (box->min.y + box->max.y) * 0.5f};
}

static inline bool IsNear_710027a92c(f32 a, f32 b) {
    return a - 0.001f <= b && a + 0.001f >= b;
}

static inline const CVector2D& VertexAt_710027a92c(const UnkMesh_l27a92c* mesh, u16 index) {
    return mesh->vertices[index];
}

// Whether the point lies in the box, or on its border.
static inline bool Holds_710027a92c(const UnkNavMeshBox* box, CVector2D point) {
    if (!(point.x >= box->min.x) && !(IsNear_710027a92c(point.x, box->min.x)))
        return false;
    if (!(point.x <= box->max.x) && !(IsNear_710027a92c(point.x, box->max.x)))
        return false;
    if (!(point.y >= box->min.y) && !(IsNear_710027a92c(point.y, box->min.y)))
        return false;
    if (!(point.y <= box->max.y) && !(IsNear_710027a92c(point.y, box->max.y)))
        return false;
    return true;
}

static inline bool Accepts_710027a92c(UnkNavMesh* self, const UnkNavMeshBox* box, UnkNavMeshCell* cell, u32 flags,
                                      bool all) {
    return fn_71002af6fc(reinterpret_cast<UnkRegion_710027a41c*>(cell), flags) &&
           fn_710027a710(self, reinterpret_cast<const UnkNavBoxA710*>(box), cell, all);
}

// A list of cell ids seen without its capacity: the first element only marks where they start.
using UnkOpenIds_l27a92c = base::UnkCountedArray<u16, 1>;

static inline bool Contains_710027a92c(UnkOpenIds_l27a92c* list, u16 id) {
    return std::find(list->begin(), list->end(), id) != list->end();
}

bool fn_710027a92c(UnkNavMesh* self, const UnkNavMeshBox* box, u32 flags, bool all, bool flood,
                   UnkNavMeshIdList<1024>* out) {
    UnkMesh_l27a92c* mesh = reinterpret_cast<UnkMesh_l27a92c*>(self);
    UnkCellIds_l27a92c<1024>* found = reinterpret_cast<UnkCellIds_l27a92c<1024>*>(out);
    found->count = 0;
    if (flood) {
        u16 start;
        {
            CVector2D centre = Centre_710027a92c(box);
            start = CNavMesh_FindCellIndexAtPoint(self, &centre, flags);
        }
        UnkCellIds_l27a92c<256> pending;
        pending.count = 0;
        if (start != 0xffff && !Contains_710027a92c(reinterpret_cast<UnkOpenIds_l27a92c*>(found), start) &&
            Accepts_710027a92c(self, box, &mesh->cells[start].cell, flags, all)) {
            pending.Push(start);
            while (pending.count != 0) {
                u16 id = pending.Pop();
                found->Push(id);
                UnkNavMeshCell* cell = &mesh->cells[id].cell;
                u8 sides = SideCount_710027a92c(cell);
                for (u8 side = 0; side < sides; ++side) {
                    const UnkEdge_l27a92c* edge =
                        reinterpret_cast<const UnkEdge_l27a92c*>(fn_71002afbe4(cell, &side));
                    if (edge->neighbour != 0xffff && edge->neighbour_side != 0xff &&
                        !found->Contains(edge->neighbour) && !pending.Contains(edge->neighbour) &&
                        Accepts_710027a92c(self, box, &mesh->cells[edge->neighbour].cell, flags, all))
                        pending.Push(edge->neighbour);
                }
            }
        }
    } else {
        if (mesh->tree_count != 0) {
            UnkTreeQuery_l27a92c query(*box, all, flags, self, found);
            fn_710027adc0(reinterpret_cast<const UnkNavTree*>(&mesh->tree_nodes),
                          reinterpret_cast<const UnkNavQueryBox*>(box), reinterpret_cast<UnkNavCellQuery*>(&query),
                          false);
        } else {
            for (u16 i = 0; i < mesh->cell_count; ++i) {
                UnkNavMeshCell* cell = &mesh->cells[i].cell;
                bool holds = true;
                for (u8 side = 0; side < cell->field_0x10; ++side) {
                    UnkNavMeshSidePair ids = fn_71002afe60(cell, &side);
                    if (!Holds_710027a92c(box, VertexAt_710027a92c(mesh, ids.a))) {
                        holds = false;
                        break;
                    }
                }
                if (holds)
                    found->Push(i);
            }
        }
        if (found->count == 0 && !all) {
            CVector2D centre = Centre_710027a92c(box);
            u16 id = CNavMesh_FindCellIndexAtPoint(self, &centre, flags);
            if (id != 0xffff)
                found->Push(id);
        }
    }
    return found->count != 0;
}
