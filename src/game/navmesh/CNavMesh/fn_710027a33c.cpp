// The mesh's cell for a key (game/UnkNavMeshCell.h): the cells are a growable array of 0x70-byte
// records at +0x290 (count +0x298, capacity +0x29c, growth step +0x2a0, growing allowed +0x2a4). A key
// past the end grows the array (the reserve fn_7100279600 is called twice: to the next multiple of
// the step, then to the key) and constructs the new cells (fn_71002af630). Only the low 16 bits of the
// key are the index.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "game/UnkNavMeshCell.h"
#include "game/UnkTU367.h"
#include "game/navmesh/CNavMesh.h"

// A cell's whole record (game/UnkNavMeshCell.h lays out its start).
struct UnkNavMeshCellRecord {
    UnkNavMeshCell cell;
    u8 unk_0x68[0x8];
};
static_assert(sizeof(UnkNavMeshCellRecord) == 0x70, "UnkNavMeshCellRecord layout");

struct UnkNavMeshCellArray {
    UnkNavMeshCellRecord* data;
    u32 count;
    u32 capacity;
    u32 step;
    bool grow;
};

struct UnkNavMesh_710027a33c {
    u8 pad_0x0[0x290];
    UnkNavMeshCellArray field_0x290;
};

// The reserve, declared as src/game/navmesh/CNavMesh.cpp does (its cells by their load layout).
struct UnkNavLoadCell;

// Reserves for an element at `index`, constructs the cells up to it and sets the count.
static inline void Grow_710027a33c(UnkNavMeshCellArray* self, u32 index) {
    u32 capacity = self->capacity;
    if (capacity <= index && self->step != 0)
        capacity = (index / self->step + 1) * self->step;
    auto* vector = reinterpret_cast<base::global::CRntVector<UnkNavLoadCell>*>(self);
    fn_7100279600(vector, capacity);
    u32 n = index + 1;
    fn_7100279600(vector, n);
    for (u32 i = self->count; i < n; ++i)
        fn_71002af630(&self->data[i].cell);
    self->count = n;
}

UnkNavMeshCell* fn_710027a33c(UnkNavMesh* mesh, u16 key) {
    auto* cells = &reinterpret_cast<UnkNavMesh_710027a33c*>(mesh)->field_0x290;
    if (cells->grow && cells->count <= key)
        Grow_710027a33c(cells, key);
    return &cells->data[key].cell;
}
