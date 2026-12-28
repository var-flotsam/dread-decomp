// UnkTU2772 (nn::atk): rounds a signed size up to a multiple of 8.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

s64 fn_7101212d88(s32 size) {
    return (static_cast<s64>(size) + 7) & ~static_cast<s64>(7);
}
