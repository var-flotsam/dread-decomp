// CNavMeshItemStage's unit: whether the navmesh cell for a key links to one of the objects the stage holds.
// Names and layouts are placeholders.
#include "game/UnkNavMeshCell.h"
#include "game/UnkNavMeshManager.h"
#include "types.h"

struct UnkCellLinkView_9c5ca0 {
    u8 pad_0x0[0x68];
    void* field_0x68;
};

struct UnkItemStage_9c5ca0 {
    u8 pad_0x0[0x10];
    void** items;  // 0x10
    u32 count;     // 0x18
};

bool fn_71009c5ca0(UnkItemStage_9c5ca0* self, u32 key) {
    UnkNavMeshManager* global = g_unk_71726a4510;
    if (!global) {
        global = static_cast<UnkNavMeshManager*>(AllocateObject(0x62ec8, 0x3f));
        fn_7100ebf278(global);
        g_unk_71726a4510 = global;
    }
    bool linked = false;
    if ((~key & 0xffff) != 0 && global->navmesh) {
        auto* cell = reinterpret_cast<UnkCellLinkView_9c5ca0*>(fn_710027a33c(global->navmesh, key));
        for (void **it = self->items, **end = it + self->count; it != end; ++it) {
            if (*it == cell->field_0x68) {
                linked = true;
                break;
            }
        }
    }
    return linked;
}
