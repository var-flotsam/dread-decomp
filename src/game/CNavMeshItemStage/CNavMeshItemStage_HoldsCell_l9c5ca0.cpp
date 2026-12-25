// CNavMeshItemStage's unit: whether the navmesh cell of an index links to one of the objects the stage holds.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkNavMeshCell.h"
#include "game/UnkNavMeshManager.h"
#include "types.h"

namespace base { namespace reflection { struct ReflectedObject; } }

struct UnkCellLink_l9c5ca0 {
    u8 pad_0x0[0x68];
    void* field_0x68;  // what the cell belongs to
};

struct UnkItemStage_l9c5ca0 {
    u8 pad_0x0[0x10];
    void** items;  // 0x10
    u32 count;     // 0x18

    bool Holds(const void* item) const {
        for (void **it = items, **end = items + count; it != end; ++it) {
            if (*it == item)
                return true;
        }
        return false;
    }
};

static inline UnkNavMeshManager* NavMeshManager() {
    UnkNavMeshManager* manager = g_unk_71726a4510;
    if (!manager) {
        manager = static_cast<UnkNavMeshManager*>(AllocateObject(0x62ec8, 0x3f));
        fn_7100ebf278(manager);
        g_unk_71726a4510 = manager;
    }
    return manager;
}

bool fn_71009c5ca0(base::reflection::ReflectedObject* item, u16 cell) {
    const UnkItemStage_l9c5ca0* self = reinterpret_cast<const UnkItemStage_l9c5ca0*>(item);
    UnkNavMesh* mesh = NavMeshManager()->navmesh;
    if (cell == 0xffff || !mesh)
        return false;
    return self->Holds(reinterpret_cast<const UnkCellLink_l9c5ca0*>(fn_710027a33c(mesh, cell))->field_0x68);
}
