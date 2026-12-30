// Unit 46 of tools/tu_map.py (the input system's controller part): whether the binding stored under a controller id
// (0xfd meaning the current one at +8) holds an item; the flat map is the one of
// src/base/input/UnkInputMap_Remove_b67a1.cpp.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "game/UnkFlatMap_710006d9bc.h"
#include "types.h"

struct UnkInputOwner_b0232_ovb0232 {
    u8 pad_0x0[0x8];
    u32 current;  // 0x8
    u8 pad_0xc[0xc];
    UnkFlatMap_710006d9bc map;  // 0x18
};

bool fn_710006d7d8(UnkInputOwner_b0232_ovb0232* self, u32 item, u32 id) {
    if (id == 0xfd)
        id = self->current;
    base::global::CRntVector<u32>* it = self->map.Find(id);
    if (it == self->map.values + self->map.count)
        return false;
    u32* p = it->data;
    for (u64 n = it->count; n != 0; --n, ++p)
        if (*p == item)
            return true;
    return false;
}
