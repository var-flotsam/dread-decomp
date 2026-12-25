// Unit 376: whether a two-ended navmesh link can be used under the caller's flags, blocked sides,
// allowed vertices and width.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/GetOrGrowOwnedListAt.h"
#include "game/UnkNavMeshCell.h"
#include "game/UnkTU367.h"
#include "types.h"

using Mesh = UnkNavMesh;
bool fn_710027c7c4(Mesh* mesh, u16* cell, u8* side, u32 flags, f32 limit);

struct UnkNavLink;
struct UnkNavMeshLinks;

struct UnkSize2f {
    f32 x, y;
    UnkSize2f(f32 x, f32 y) : x(x), y(y) {}
    UnkSize2f(const UnkSize2f& o) : x(o.x), y(o.y) {}
};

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

static inline bool Contains_l2b63a0(const UnkVertexList_2b63a0& list, const u16& vertex) {
    for (u32 i = 0; i < list.count; ++i) {
        if (list.data[i] == vertex)
            return true;
    }
    return false;
}

static inline bool IsCellOpen_l2b63a0(UnkNavMesh* mesh, u16 cell, u32 flags) {
    return fn_71002af6fc(reinterpret_cast<UnkRegion_710027a41c*>(fn_710027a328(mesh, cell)), flags);
}

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
bool fn_71002b63a0(UnkNavLink* link, UnkNavMeshLinks* links, const UnkSize2f& size, u32 flags, u32 ends, void* blocked,
                   void* vertices, bool check_cells) {
    auto* self = reinterpret_cast<UnkLink_2b63a0*>(link);
    auto* mesh = reinterpret_cast<UnkNavMesh*>(links);
    const auto* allowed = static_cast<const UnkVertexList_2b63a0*>(vertices);
    if (!self->valid || self->cell_a == 0xffff || self->cell_b == 0xffff)
        return false;
    if ((self->side_a != 0xff ? 2u : 1u) != ends)
        return false;
    if (!IsCellOpen_l2b63a0(mesh, self->cell_a, flags) || !IsCellOpen_l2b63a0(mesh, self->cell_b, flags))
        return false;

    bool ok = true;
    if (check_cells) {
        for (const u16& cell : self->cells) {
            if (!IsCellOpen_l2b63a0(mesh, cell, flags)) {
                ok = false;
                break;
            }
        }
    }

    if (blocked && ok) {
        bool first_free = true;
        for (const UnkSideRef_2b63a0& ref : self->first) {
            if (fn_71002882d0(blocked, ref.cell, ref.side)) {
                first_free = false;
                break;
            }
        }
        if (!first_free)
            return false;
        bool second_free = true;
        for (const UnkSideRef_2b63a0& ref : self->second) {
            if (fn_71002882d0(blocked, ref.cell, ref.side)) {
                second_free = false;
                break;
            }
        }
        ok = second_free;
    }

    if (allowed && ok) {
        for (UnkSideRef_2b63a0& ref : self->first) {
            UnkNavMeshSidePair ids = fn_71002afe60(fn_710027a328(mesh, ref.cell), &ref.side);
            if (!Contains_l2b63a0(*allowed, ids.a) || !Contains_l2b63a0(*allowed, ids.b))
                return false;
        }
        for (UnkSideRef_2b63a0& ref : self->second) {
            UnkNavMeshSidePair ids = fn_71002afe60(fn_710027a328(mesh, ref.cell), &ref.side);
            if (!Contains_l2b63a0(*allowed, ids.a) || !Contains_l2b63a0(*allowed, ids.b))
                return false;
        }
    }
    if (!ok)
        return false;

    if (self->side_a != 0xff && fn_710027c7c4(mesh, &self->cell_a, &self->side_a, flags, size.x * 0.5f))
        return false;
    if (self->side_b != 0xff && fn_710027c7c4(mesh, &self->cell_b, &self->side_b, flags, size.x * 0.5f))
        return false;
    return true;
}
