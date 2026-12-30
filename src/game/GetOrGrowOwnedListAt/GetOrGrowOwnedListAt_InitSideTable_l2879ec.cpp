// Unit 364 (tools/tu_map.py): sets up a per-cell table of side flags for a navigation mesh: one byte array per
// cell, a cleared byte for each of its sides, and two groups of three empty arrays.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/DeferredSet.h"
#include "base/global/CRntVector.h"
#include "game/UnkNavMeshCell.h"
#include "game/UnkTU364.h"
#include "game/navmesh/CNavMesh.h"
#include "types.h"

using base::global::CRntVector;

struct UnkSideTable_l2879ec {
    CRntVector<CRntVector<u8>> cells;  // 0x0, one flag per side of each cell
    base::DeferredSet<void> sets[2];   // 0x28

    // The flags of one cell, growing the table to reach it.
    CRntVector<u8>* Cell(u32 index) {
        return reinterpret_cast<CRntVector<u8>*>(
            GetOrGrowOwnedListAt(reinterpret_cast<CRntVector<UnkOwnedList>*>(&cells), index));
    }
};
static_assert(sizeof(UnkSideTable_l2879ec) == 0x128, "layout");

void fn_71002879ec(UnkSideTable_l2879ec* self, UnkNavMesh* mesh) {
    new (&self->cells) CRntVector<CRntVector<u8>>(0x57);
    new (&self->sets[0]) base::DeferredSet<void>{CRntVector<void*>(0xf), CRntVector<void*>(0xf),
                                                 CRntVector<void*>(0xf), false};
    new (&self->sets[1]) base::DeferredSet<void>{CRntVector<void*>(0xf), CRntVector<void*>(0xf),
                                                 CRntVector<void*>(0xf), false};
    self->cells.Reserve(fn_710027a320(mesh));
    for (u16 i = 0; i < fn_710027a320(mesh); ++i) {
        *self->Cell(i) = CRntVector<u8>(0x57);
        self->Cell(i)->Reserve(fn_710027a328(mesh, i)->field_0x10);
        for (u8 j = 0; j < fn_710027a328(mesh, i)->field_0x10; ++j)
            self->Cell(i)->GrowAt(j) = 0;
    }
}
