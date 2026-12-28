// Scales a value by 5 when the key's entry in the navmesh manager's current mesh
// (game/UnkNavMeshManager.h; the manager is created on first use) answers true. Skipped when
// the low 16 bits of the key are all ones or the flag at 0x611 of the owner's linked object is
// set.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "game/UnkNavMeshCell.h"
#include "game/UnkNavMeshManager.h"
#include "types.h"

struct UnkLinked_569f34 {
    u8 pad_0x0[0x611];
    u8 field_0x611;
};

struct UnkOwner_7100569f34 {
    u8 pad_0x0[0x29ee0];
    UnkLinked_569f34* field_0x29ee0;
};


f32 fn_7100569f34(UnkOwner_7100569f34* self, void* unused, u32 key, f32 value) {
    if ((~key & 0xffff) == 0)
        return value;
    if (self->field_0x29ee0->field_0x611)
        return value;
    UnkNavMeshManager* global = g_unk_71726a4510;
    if (!global) {
        global = static_cast<UnkNavMeshManager*>(AllocateObject(0x62ec8, 0x3f));
        fn_7100ebf278(global);
        g_unk_71726a4510 = global;
    }
    if (fn_71002b005c(fn_710027a33c(global->navmesh, key)))
        value = value * 5.0f;
    return value;
}
