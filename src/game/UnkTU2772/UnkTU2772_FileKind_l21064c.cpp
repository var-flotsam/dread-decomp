// UnkTU2772 (nn::atk): sorts a reference by its type id: 0x220c is kind 0, 0x220d is kind 1, and an
// empty or unknown one is kind 2.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkAtkHeader {
    u16 type;  // 0x0
};

s32 fn_710121064c(const UnkAtkHeader* header) {
    switch (header->type) {
    case 0x220c:
        return 0;
    case 0x220d:
        return 1;
    case 0:
        return 2;
    default:
        return 2;
    }
}
