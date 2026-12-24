// UnkTU811 (CEmmyAIComponent's unit): stores a list of names and two points, then adds every side of the
// navmesh cells around each point to the component's key table and hands the table on. Names and layouts are
// placeholders.
#include "base/global/CRntVector.h"
#include "base/math/CVector.h"
#include "game/UnkNavMeshCell.h"
#include "game/UnkNavMeshManager.h"
#include "game/UnkTU2702.h"
#include "types.h"

using base::math::CVector2D;

struct UnkHashTable;
struct UnkStrIdFixedList_l5551c0;

template <u32 N>
struct UnkNavMeshIdList;  // a count and up to N cell ids

// The same list, its ids in raw storage.
struct UnkCellIdList_l554f18 {
    u32 count;
    u8 storage[1024 * sizeof(u16)];

    UnkCellIdList_l554f18() : count(0) {}
    ~UnkCellIdList_l554f18() { count = 0; }

    u16* begin() { return reinterpret_cast<u16*>(storage); }
    u16* end() { return begin() + count; }
};

struct UnkNavMeshBox {
    CVector2D min;
    CVector2D max;
};

void fn_71002b26fc(UnkHashTable* self, u16 id, u8 kind);
void fn_710027a92c(UnkNavMesh* self, const UnkNavMeshBox* box, u32 flags, u32, u32, UnkNavMeshIdList<1024>* out);
UnkStrIdFixedList_l5551c0* fn_71005551c0(UnkStrIdFixedList_l5551c0* self, const UnkStrIdFixedList_l5551c0* other);

struct UnkEmmyAI_l554f18 {
    u8 pad_0x0[0x2a300];
    u8 cellKeys[0x5c];  // 0x2a300, the table of cell sides
    u32 keyCount;       // 0x2a35c, the table's node count
    u8 pad_0x2a360[0x2a5a8 - 0x2a360];
    u8 names[0x44];   // 0x2a5a8, a fixed list of string ids
    CVector2D first;   // 0x2a5ec
    CVector2D second;  // 0x2a5f4
};
static_assert(__builtin_offsetof(UnkEmmyAI_l554f18, first) == 0x2a5ec, "UnkEmmyAI_l554f18 layout");

static inline UnkNavMesh* CurrentMesh() {
    UnkNavMeshManager* manager = g_unk_71726a4510;
    if (!manager) {
        manager = static_cast<UnkNavMeshManager*>(AllocateObject(sizeof(UnkNavMeshManager), 0x3f));
        fn_7100ebf278(manager);
        g_unk_71726a4510 = manager;
    }
    return manager->navmesh;
}

// Adds every side of the cells in the box around `point`.
static inline void AddCellsAround(UnkEmmyAI_l554f18* self, UnkNavMesh* mesh, const CVector2D& point,
                                  UnkCellIdList_l554f18& cells) {
    f32 left = point.x - 200.0f;
    f32 bottom = point.y - 300.0f;
    f32 right = point.x + 200.0f;
    f32 top = point.y + 200.0f;
    UnkNavMeshBox box = {{left, bottom}, {right, top}};
    fn_710027a92c(mesh, &box, 0x1e, 0, 1, reinterpret_cast<UnkNavMeshIdList<1024>*>(&cells));
    for (u16 id : cells) {
        UnkNavMeshCell* cell = fn_710027a33c(mesh, id);
        for (u8 side = 0; side < cell->field_0x10; ++side)
            fn_71002b26fc(reinterpret_cast<UnkHashTable*>(self->cellKeys), id, side);
    }
}

void fn_7100554f18(UnkEmmyAI_l554f18* self, const UnkStrIdFixedList_l5551c0* names, const CVector2D* first,
                   const CVector2D* second) {
    fn_71005551c0(reinterpret_cast<UnkStrIdFixedList_l5551c0*>(self->names), names);
    self->first.x = first->x;
    self->first.y = first->y;
    self->second.x = second->x;
    self->second.y = second->y;

    UnkCellIdList_l554f18 cells;
    UnkNavMesh* mesh = CurrentMesh();
    if (mesh) {
        AddCellsAround(self, mesh, self->first, cells);
        AddCellsAround(self, mesh, self->second, cells);
    }

    void* keys = self->cellKeys;
    if (self->keyCount != 0)
        fn_710110f744(self, keys);
    else
        fn_710110f8ac(self, keys);
}
