// Unit 376: whether a two-ended navmesh link can be used under the caller's flags, blocked sides,
// allowed vertices and width. Names and layouts are placeholders.
#include "game/GetOrGrowOwnedListAt.h"
#include "game/UnkNavMeshCell.h"
#include "game/UnkTU367.h"
#include "types.h"

bool fn_710027c7c4(UnkNavMesh* mesh, u16* cell, u8* side, u32 flags, f32 limit);

struct UnkSideRef_2b63a0 {
    u16 cell;
    u8 side;
    u8 pad_0x3;
};

template <typename T>
struct UnkArray_2b63a0 {
    T* data;
    u32 count;
    u8 pad_0xc[0x1c];
    T* begin() const { return data; }
    T* end() const { return data + count; }
};

struct UnkLink_2b63a0 {
    bool valid;
    u8 side_a;
    u16 cell_a;
    u8 pad_0x4[0x18];
    u8 side_b;
    u8 pad_0x1d;
    u16 cell_b;
    u8 pad_0x20[0x38];
    UnkArray_2b63a0<u16> cells;               // +0x58
    u8 pad_0x80[0x28];
    UnkArray_2b63a0<UnkSideRef_2b63a0> first;  // +0xa8
    UnkArray_2b63a0<UnkSideRef_2b63a0> second;  // +0xd0
};
static_assert(__builtin_offsetof(UnkLink_2b63a0, cells) == 0x58, "UnkLink_2b63a0 layout");
static_assert(__builtin_offsetof(UnkLink_2b63a0, first) == 0xa8, "UnkLink_2b63a0 layout");
static_assert(__builtin_offsetof(UnkLink_2b63a0, second) == 0xd0, "UnkLink_2b63a0 layout");

struct UnkVertexList_2b63a0 {
    const u16* data;
    u32 count;
};

static inline bool Contains(const UnkVertexList_2b63a0& list, const u16& vertex) {
    for (u32 i = 0; i < list.count; ++i) {
        if (list.data[i] == vertex)
            return true;
    }
    return false;
}

static inline bool IsSideAllowed(UnkNavMesh* mesh, UnkSideRef_2b63a0& ref, const UnkVertexList_2b63a0& list) {
    UnkNavMeshSidePair ids = fn_71002afe60(fn_710027a328(mesh, ref.cell), &ref.side);
    return Contains(list, ids.a) && Contains(list, ids.b);
}

static inline bool IsCellOpen(UnkNavMesh* mesh, u16 cell, u32 flags) {
    return fn_71002af6fc(reinterpret_cast<UnkRegion_710027a41c*>(fn_710027a328(mesh, cell)), flags);
}

static inline bool AreCellsOpen(UnkNavMesh* mesh, const UnkArray_2b63a0<u16>& cells, u32 flags) {
    bool open = true;
    for (const u16& cell : cells) {
        open &= IsCellOpen(mesh, cell, flags);
        if (!open)
            break;
    }
    return open;
}

static inline bool AreSidesUnblocked(void* blocked, const UnkArray_2b63a0<UnkSideRef_2b63a0>& sides) {
    bool open = true;
    for (const UnkSideRef_2b63a0& ref : sides) {
        open &= !fn_71002882d0(blocked, ref.cell, ref.side);
        if (!open)
            break;
    }
    return open;
}

bool fn_71002b63a0(UnkLink_2b63a0* self, UnkNavMesh* mesh, const f32& width, u32 flags, s32 ends,
                   void* blocked, const UnkVertexList_2b63a0* allowed, bool check_cells) {
    if (!self->valid || self->cell_a == 0xffff || self->cell_b == 0xffff)
        return false;
    if ((self->side_a != 0xff ? 2 : 1) != ends)
        return false;
    if (!IsCellOpen(mesh, self->cell_a, flags) || !IsCellOpen(mesh, self->cell_b, flags))
        return false;

    bool ok = true;
    if (check_cells)
        ok = AreCellsOpen(mesh, self->cells, flags);

    if (blocked && ok) {
        if (!AreSidesUnblocked(blocked, self->first))
            return false;
        ok = AreSidesUnblocked(blocked, self->second);
    }

    if (allowed && ok) {
        for (UnkSideRef_2b63a0& ref : self->first) {
            if (!IsSideAllowed(mesh, ref, *allowed))
                return false;
        }
        for (UnkSideRef_2b63a0& ref : self->second) {
            if (!IsSideAllowed(mesh, ref, *allowed))
                return false;
        }
    }
    if (!ok)
        return false;

    if (self->side_a != 0xff && fn_710027c7c4(mesh, &self->cell_a, &self->side_a, flags, width * 0.5f))
        return false;
    if (self->side_b != 0xff && fn_710027c7c4(mesh, &self->cell_b, &self->side_b, flags, width * 0.5f))
        return false;
    return true;
}
