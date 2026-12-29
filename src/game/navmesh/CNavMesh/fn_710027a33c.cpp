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

// NON_MATCHING(minor): same behaviour; the original counts the new cells down from (key - count) + 1,
// ours counts a negated counter up to zero (92%).
UnkNavMeshCell* fn_710027a33c(UnkNavMesh* mesh, u16 key) {
    auto* cells = &reinterpret_cast<UnkNavMesh_710027a33c*>(mesh)->field_0x290;
    if (cells->grow) {
        u32 index = key;
        if (cells->count <= index) {
            u32 capacity = cells->capacity;
            if (capacity <= index && cells->step != 0)
                capacity = (index / cells->step + 1) * cells->step;
            auto* vector = reinterpret_cast<base::global::CRntVector<UnkNavLoadCell>*>(cells);
            fn_7100279600(vector, capacity);
            fn_7100279600(vector, index + 1);
            u32 count = cells->count;
            if (count <= index) {
                // Counted down from the number of new cells.
                u32 n = index - count + 1;
                u64 i = count;
                do {
                    fn_71002af630(&cells->data[i].cell);
                    ++i;
                } while (--n != 0);
            }
            cells->count = index + 1;
        }
    }
    return &cells->data[key].cell;
}
