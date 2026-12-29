// CAIManager::CTunableAIManager: passes the last element's vector of the entry stored under a key to a callee.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkArrayMap_7100daad48.h"
#include "game/UnkTU55.h"

struct UnkTunableManager_ldaad48 {
    u8 pad_0x0[0xbc8];
    UnkArrayMap_7100daad48 map;  // 0xbc8
};

bool fn_7100daad48(UnkTunableManager_ldaad48* self, u32 key, void* target) {
    if (!self->map.Has(key))
        return false;
    UnkArray_7100daad48& entry = self->map.At(key);
    if (entry.count == 0)
        return false;
    fn_710007b444(target, reinterpret_cast<const UnkVec3*>(&(&entry.items[entry.count])[-1].vec));
    return true;
}
