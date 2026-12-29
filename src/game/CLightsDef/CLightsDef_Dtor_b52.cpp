// CLightsDef unit (tools/tu_map.py unit 2529): the destructors of the object inside
// src/game/CLightManager/fn_7100e0ccf8.cpp's pair (the 0x58-byte base, fn_7100016f88, then a
// file-path id at +0x58 and an array at +0x60): the vtable, the array cleared (fn_7100da0870) and
// freed, the id released, then the base destructor; fn_7100d9ef14 also frees the object.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkDestructors.h"
#include "base/core/CAsset.h"
#include "game/CLightsDef.h"
#include "game/UnkClearedArray_untyped.h"
#include "types.h"

struct UnkLightsDefBase_b52 {
    void** vtable;
    u8 unk_0x8[0x50];
    ~UnkLightsDefBase_b52() { fn_7100016f88(this); }
};

struct UnkLightsDefObj_b52 : UnkLightsDefBase_b52 {
    base::UnkStrIdMemberOf<g_file_path_pool> path;  // 0x58
    UnkClearedArray array;                          // 0x60

    ~UnkLightsDefObj_b52() { vtable = &g_unk_7101aa9140[2]; }
};

void CLightsDef_Destroy(UnkLightsDefObj_b52* self) {
    self->~UnkLightsDefObj_b52();
}

// By reference: the object is known to exist, so the delete has no null check.
void CLightsDef_DestroyAndDelete(UnkLightsDefObj_b52& self) {
    delete &self;
}
