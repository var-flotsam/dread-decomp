// UnkTU2772 (nn::atk): clamps a byte-sized enum value to at most 2.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

u32 fn_71012132d0(u8 value) {
    switch (value) {
    case 0: return 0;
    case 1: return 1;
    case 2: return 2;
    default: return 2;
    }
}
