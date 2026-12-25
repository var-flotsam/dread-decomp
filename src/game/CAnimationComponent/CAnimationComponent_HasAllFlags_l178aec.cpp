// CAnimationComponent's unit: tests whether every bit of a mask is set in the flags at +0x70.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkAnimComp_l178aec {
    u8 pad_0x0[0x70];
    u32 flags;  // 0x70
};

bool fn_7101178aec(UnkAnimComp_l178aec* self, const u32* mask) {
    return (~self->flags & *mask) == 0;
}
