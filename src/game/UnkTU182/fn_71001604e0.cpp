// Unit 182: sets a texture builder's component swizzle for a format: one-channel formats repeat red
// (with alpha one, green or alpha), everything else keeps red, green, blue, alpha.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

// The swizzle values: zero, one, then the red, green, blue and alpha components.
enum UnkSwizzle_l1604e0 {
    SWIZZLE_ZERO,
    SWIZZLE_ONE,
    SWIZZLE_R,
    SWIZZLE_G,
    SWIZZLE_B,
    SWIZZLE_A,
};

extern void (*g_unk_716e29b128)(void* builder, s32 r, s32 g, s32 b, s32 a);

void fn_71001604e0(void* builder, s32 format) {
    // The code shows that one or two formats are listed apart with the default's swizzle, not which;
    // 37 (RGBA8) is a guess.
    switch (format) {
    case 1:
        g_unk_716e29b128(builder, SWIZZLE_R, SWIZZLE_R, SWIZZLE_R, SWIZZLE_ONE);
        break;
    case 13:
    case 14:
    case 18:
        g_unk_716e29b128(builder, SWIZZLE_R, SWIZZLE_R, SWIZZLE_R, SWIZZLE_G);
        break;
    case 51:
    case 53:
        g_unk_716e29b128(builder, SWIZZLE_R, SWIZZLE_R, SWIZZLE_R, SWIZZLE_A);
        break;
    case 37:
        g_unk_716e29b128(builder, SWIZZLE_R, SWIZZLE_G, SWIZZLE_B, SWIZZLE_A);
        break;
    default:
        g_unk_716e29b128(builder, SWIZZLE_R, SWIZZLE_G, SWIZZLE_B, SWIZZLE_A);
        break;
    }
}
