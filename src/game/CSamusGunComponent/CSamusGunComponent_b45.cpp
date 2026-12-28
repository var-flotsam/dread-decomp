// CSamusGunComponent (tools/tu_map.py; the name from reflection): with the flag at +0x340 set,
// whether the kind is 0, 1 or 6.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkSamusGun_b45a2 {
    u8 pad_0x0[0x340];
    bool field_0x340;
};

bool fn_710085aa34(UnkSamusGun_b45a2* self, u32 kind) {
    if (self->field_0x340) {
        if (kind < 2)
            return true;
        return kind == 6;
    }
    return false;
}
