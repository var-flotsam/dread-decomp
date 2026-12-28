// Unit 815: returns one of three lazily built colours (scaled by 5) by state, or the default
// colour for INT_MAX.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <climits>

#include "base/math/CVectorOps.h"
#include "types.h"

using base::math::CVector4D;
using base::math::UnkVector4D;

__attribute__((visibility("hidden"))) extern const CVector4D g_unk_7101649f44;

// Statics of this TU that aren't reconstructed: padding that puts the colours at
// their original offsets in the TU's merged globals (see layout_gap in gen_reflection.py).
namespace {
alignas(8) char unk_statics_0[0x8];
alignas(8) char unk_statics_1[0x8];
char unk_statics_anchor;
}  // namespace
void refl_UnkStaticsUse_7100572130(void** out) {
    out[0] = unk_statics_0;
    out[1] = unk_statics_1;
    out[2] = &unk_statics_anchor;
}

// CLEANUP(steering): padding: the unit's header ids in front of the guard
const CVector4D* fn_7100572130(s32 state) {
    static const UnkVector4D s_colors[3] asm("g_unk_71726e33b0") = {
        CVector4D{0.01f, 0.5f, 1.0f, 1.0f} * 5.0f,
        CVector4D{1.0f, 0.7f, 0.01f, 1.0f} * 5.0f,
        CVector4D{1.0f, 0.002f, 0.001f, 1.0f} * 5.0f,
    };
    if (state == INT_MAX) {
        return &g_unk_7101649f44;
    }
    return &s_colors[state];
}
