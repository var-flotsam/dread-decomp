// CAnimationComponent's unit: tests whether every bit of a mask is set in the flags at +0x70.
// Inferred names, layouts and comments are unchecked unless marked.
#include "types.h"

struct UnkAnimComp_l178aec {
    u8 pad_0x0[0x70];
    u32 flags;  // 0x70
};

bool fn_7101178aec(UnkAnimComp_l178aec* self, const u32* mask) {
    return (~self->flags & *mask) == 0;
}
