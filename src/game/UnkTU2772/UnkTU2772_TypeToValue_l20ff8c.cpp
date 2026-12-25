// UnkTU2772 (nn::atk): maps a sound record's type id 0x2201..0x2203 to a sound kind (1, 2, 3; 0 for any
// other type).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkAtkNamedRecord2 {
    u8 pad_0x0[0xc];
    u16 type;  // 0xc
};

u32 fn_710120ff8c(const UnkAtkNamedRecord2* record) {
    switch (record->type) {
    case 0x2201: return 2;  // stream sound
    case 0x2202: return 3;  // wave sound
    case 0x2203: return 1;  // sequence sound
    default: return 0;
    }
}
