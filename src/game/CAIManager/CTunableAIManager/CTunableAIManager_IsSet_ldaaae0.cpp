// CAIManager::CTunableAIManager: whether the entry stored under a key holds a non-zero value at +8.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkArrayMap_7100daad48.h"

struct UnkTunableManager_ldaaae0 {
    u8 pad_0x0[0xbc8];
    UnkArrayMap_7100daad48 map;  // 0xbc8
};

bool fn_7100daaae0(UnkTunableManager_ldaaae0* self, u32 key) {
    if (!self->map.Has(key))
        return false;
    return self->map.At(key).count != 0;
}
