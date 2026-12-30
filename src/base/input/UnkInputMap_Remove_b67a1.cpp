// From unit 46 of tools/tu_map.py (the controllers' part of the input system): removes the entry
// stored under an id from a flat map (0x28-byte values at +0x18, u32 ids at +0x20, count at +0x28),
// id 0xfd meaning the current one at +8 (fn_710006d4d0).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "game/UnkFlatMap_710006d9bc.h"
#include "types.h"

struct UnkInputEntryMap_b67a1;
struct UnkInputEntry_b67a1;
// Returns the entry now at `it` (src/game/UnkTU46/fn_710006d9bc.cpp); not used here.
UnkInputEntry_b67a1* fn_710006d9bc(UnkInputEntryMap_b67a1* map, UnkInputEntry_b67a1* it);

struct UnkInputOwner_b67a1 {
    u8 pad_0x0[0x8];
    u32 current;  // 0x8
    u8 pad_0xc[0xc];
    UnkFlatMap_710006d9bc map;  // 0x18
};

void fn_710006d4d0(UnkInputOwner_b67a1* self, u32 id) {
    if (id == 0xfd)
        id = self->current;
    base::global::CRntVector<u32>* it = self->map.Find(id);
    if (it != self->map.values + self->map.count)
        fn_710006d9bc(reinterpret_cast<UnkInputEntryMap_b67a1*>(&self->map),
                      reinterpret_cast<UnkInputEntry_b67a1*>(it));
}
