// navmesh::CNavMesh's unit: tests a candidate cell's corners (or their centroid) against the query and, when it
// passes, appends the cell's id to the query's result list.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "game/UnkNavMeshCell.h"
#include "game/UnkTU108.h"
#include "game/UnkTU367.h"
#include "types.h"

struct UnkNavPoint_l28055c {
    f32 x;
    f32 y;

    UnkNavPoint_l28055c() : x(0.0f), y(0.0f) {}
    UnkNavPoint_l28055c(const UnkNavPoint_l28055c& other) : x(other.x), y(other.y) {}
};

// A cell record of the mesh's array at +0x290 (0x70 bytes).
struct UnkNavCellSlot_l28055c {
    u8 pad_0x0[0x10];
    u32 side_count;  // +0x10, only the low byte counts
    u8 pad_0x14[0x5c];

    u8 SideCount() const { return side_count; }
};
static_assert(sizeof(UnkNavCellSlot_l28055c) == 0x70, "UnkNavCellSlot_l28055c size");

struct UnkNavMesh_l28055c {
    u8 pad_0x0[0x290];
    UnkNavCellSlot_l28055c* cells;  // +0x290
    u8 pad_0x298[0x20];
    UnkNavPoint_l28055c* vertices;  // +0x2b8

    const UnkNavPoint_l28055c& GetVertex(u16 index) const { return vertices[index]; }
};

struct UnkNavCellQuery_l28055c {
    u8 pad_0x0[0x48];
    bool use_centroid;         // +0x48
    u32 flags;                 // +0x4c
    UnkNavMesh_l28055c* mesh;  // +0x50
    base::global::CRntVector<u16>* result;  // +0x58
};

struct UnkNavCandidate_l28055c {
    u8 pad_0x0[0x10];
    u32 id;  // +0x10, the cell index in the low 16 bits; the top bit marks a cell
};

// CLEANUP(steering): goto: leaves the corner loop for the accept code, past the all-failed return
bool fn_710028055c(UnkNavCellQuery_l28055c* self, UnkNavCandidate_l28055c* candidate) {
    u32 id = candidate->id;
    if ((s32)id >= 0)
        return true;
    UnkNavCellSlot_l28055c* cell = &self->mesh->cells[id & 0xffff];
    if (!fn_71002af6fc(reinterpret_cast<UnkRegion_710027a41c*>(cell), self->flags))
        return true;

    // With the centroid, every corner must pass (a failure returns at once); without, one corner is enough.
    bool use_centroid = self->use_centroid;
    UnkNavPoint_l28055c sum;
    for (u8 side = 0; side < cell->SideCount(); ++side) {
        UnkNavMeshSidePair pair = fn_71002afe60(reinterpret_cast<UnkNavMeshCell*>(cell), &side);
        UnkNavPoint_l28055c point = self->mesh->GetVertex(pair.a);
        if (self->use_centroid) {
            sum.x += point.x;
            sum.y += point.y;
            if (!fn_7100116de0(reinterpret_cast<UnkEntry*>(self), &point, 0, 1, 7.0710678f))
                return true;
        } else if (fn_7100116de0(reinterpret_cast<UnkEntry*>(self), &point, 0, 1, 7.0710678f)) {
            // One corner is enough without the centroid: go on to the accept code.
            goto accepted;
        }
    }
    if (!use_centroid)
        return true;

accepted:
    if (self->use_centroid && cell->SideCount() != 0) {
        f32 count = cell->SideCount();
        sum.x /= count;
        sum.y /= count;
        if (!fn_7100116de0(reinterpret_cast<UnkEntry*>(self), &sum, 0, 1, 7.0710678f))
            return true;
    }
    self->result->PushBack(id);
    return true;
}
