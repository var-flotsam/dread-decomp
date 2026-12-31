// Unit 365 ("navmesh::CNavMeshGenerator"; no reliable name): grows an area from a cell over the neighbours that
// belong to no area yet, pass the same cell test and lie in the same group, and connects it with the areas it
// meets.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkNoArg.h"
#include "base/global/CRntVector.h"
#include "game/UnkNavMeshCell.h"
#include "types.h"

using base::global::CRntVector;

using UnkCellIds_l29be90 = CRntVector<u16>;

struct UnkNavLink_l29c4c0;

struct UnkNavArea_l29c4c0 {
    u32 field_0x0;
    CRntVector<u16> cells;                 // 0x8
    CRntVector<UnkNavLink_l29c4c0> links;  // 0x30
    u8 pad_0x58[0x8];
};
static_assert(sizeof(UnkNavArea_l29c4c0) == 0x60, "UnkNavArea_l29c4c0 layout");

using UnkNavAreas_l29be90 = CRntVector<UnkNavArea_l29c4c0>;

// Cells an area must not grow out of.
struct UnkCellGroup_l29be90 {
    u8 pad_0x0[0x38];
    UnkCellIds_l29be90 cells;  // 0x38
};
static_assert(sizeof(UnkCellGroup_l29be90) == 0x60, "UnkCellGroup_l29be90 layout");

using UnkCellGroups_l29be90 = CRntVector<UnkCellGroup_l29be90>;

struct UnkElem_l29c39c;
UnkElem_l29c39c* fn_710029c39c(CRntVector<UnkElem_l29c39c>* self, u32 index);

// Connects two areas both ways across the edge between cell `a_cell` and cell `b_cell`.
void fn_710029c4c0(UnkNoArg, UnkNavArea_l29c4c0* a, u16 a_cell, u8 a_side, UnkNavArea_l29c4c0* b, u16 b_cell,
                   u8 b_side);

bool fn_71002b00b4(UnkNavMeshCell* cell, UnkNavMesh* mesh, u32 flags);

// The far side of a cell's edge, as this pass reads it.
struct UnkEdgeView_l29be90 {
    u8 pad_0x0[2];
    u16 cell;  // 0x2
    u8 side;   // 0x4
};

// The index of `id` among the `count` ids, or `count` when it is not there.
inline u64 IndexOf_l29be90(u32 count, const u16* ids, const u16& id) {
    if (count == 0)
        return 0;
    for (u64 i = 0; i < count; ++i)
        if (ids[i] == id)
            return i;
    return count;
}

static inline bool Has_l29be90(const UnkCellIds_l29be90& ids, u16 id) {
    return ids.count != 0 && IndexOf_l29be90(ids.count, ids.data, id) != ids.count;
}

// The index of the area that holds `cell`, or -1.
static inline s32 AreaOf_l29be90(const UnkNavAreas_l29be90& areas, u16 cell) {
    for (u32 i = 0; i < areas.count; ++i) {
        const UnkCellIds_l29be90& cells = areas[i].cells;
        for (u64 j = 0; j < cells.count; ++j) {
            if (cells.data[j] == cell)
                return i;
        }
    }
    return -1;
}

// Puts `id` in at `index`, the end of the list. A list that cannot grow hangs, as in the original.
static inline void Append_l29be90(UnkCellIds_l29be90& ids, u64 index, const u16& id) {
    u32 count = ids.count;
    u32 capacity = ids.capacity;
    u32 new_capacity = capacity;
    if (capacity <= count && ids.step != 0)
        new_capacity = ids.GrownCapacity(count);
    if ((s32)count >= (s32)new_capacity)
        for (;;) {
        }
    if (capacity < new_capacity) {
        ids.Reserve(new_capacity);
        index = ids.count;
    }
    ids.data[index] = id;
    ++ids.count;
}

// Puts `id` in at `index`, moving the later ones up.
inline void Insert_l29be90(UnkCellIds_l29be90& ids, u32 index, const u16& id) {
    if (ids.count == index) {
        Append_l29be90(ids, index, id);
        return;
    }
    u32 capacity = ids.capacity;
    if (capacity <= ids.count && ids.step != 0)
        capacity = ids.GrownCapacity(ids.count);
    ids.Reserve(capacity);
    __builtin_memmove(&ids.data[index + 1], &ids.data[index], (ids.count - index) * sizeof(u16));
    ids.data[index] = id;
    ++ids.count;
}

static inline const UnkCellGroup_l29be90* GroupOf_l29be90(const UnkCellGroups_l29be90& groups, u16 cell) {
    for (const UnkCellGroup_l29be90& group : groups)
        if (Has_l29be90(group.cells, cell))
            return &group;
    return nullptr;
}

static inline UnkNavArea_l29c4c0* AreaAt_l29be90(UnkNavAreas_l29be90* areas, u32 index) {
    return reinterpret_cast<UnkNavArea_l29c4c0*>(
        fn_710029c39c(reinterpret_cast<CRntVector<UnkElem_l29c39c>*>(areas), index));
}

void fn_710029be90(void* self, UnkNavMesh* mesh, u16 start, UnkNavArea_l29c4c0* area,
                   CRntVector<UnkNavArea_l29c4c0>* areas, CRntVector<UnkCellGroup_l29be90>* groups) {
    UnkCellIds_l29be90 open(0xf);
    Insert_l29be90(open, 0, start);
    u32 i = 0;
    while (i < open.count) {
        u16 id = open[i];
        if (id == 0xffff)  // the original does not step past it either
            continue;
        UnkNavMeshCell* cell = fn_710027a33c(mesh, id);
        for (u8 side = 0; side < cell->field_0x10; ++side) {
            const UnkEdgeView_l29be90* edge = reinterpret_cast<UnkEdgeView_l29be90*>(fn_71002afbe4(cell, &side));
            u16 next_id = edge->cell;
            if (next_id == 0xffff)
                continue;
            s32 other = AreaOf_l29be90(*areas, next_id);
            if (other == -1) {
                UnkNavMeshCell* next = fn_710027a33c(mesh, next_id);
                if (fn_71002b00b4(cell, mesh, 1) != fn_71002b00b4(next, mesh, 1))
                    continue;
                if (groups->count != 0 &&
                    GroupOf_l29be90(*groups, *cell->Id()) != GroupOf_l29be90(*groups, *next->Id()))
                    continue;
                u64 index = IndexOf_l29be90(area->cells.count, area->cells.data, edge->cell);
                if (index == area->cells.count) {
                    Append_l29be90(area->cells, index, edge->cell);
                    u64 open_index = IndexOf_l29be90(open.count, open.data, edge->cell);
                    if (open_index == open.count)
                        Append_l29be90(open, open_index, edge->cell);
                }
            } else {
                UnkNavArea_l29c4c0* met = AreaAt_l29be90(areas, other);
                fn_710029c4c0(UnkNoArg(), area, id, side, met, edge->cell, edge->side);
            }
        }
        ++i;
    }
    open.Free();
}
