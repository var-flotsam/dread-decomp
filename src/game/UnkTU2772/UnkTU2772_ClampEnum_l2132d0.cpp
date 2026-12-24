// UnkTU2772 (nn::atk): clamps a byte-sized enum value to at most 2.
// Inferred names, layouts and comments are unchecked unless marked.
#include "types.h"

u32 fn_71012132d0(u8 value) {
    switch (value) {
    case 0: return 0;
    case 1: return 1;
    case 2: return 2;
    default: return 2;
    }
}
