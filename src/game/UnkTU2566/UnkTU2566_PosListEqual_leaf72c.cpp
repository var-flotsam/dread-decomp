// Unit 2566 (minimap manager): equality of two arrays of keyed positions: the same keys, positions within a
// tolerance.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/math/UnkScaleTolerance.h"
#include "types.h"

struct UnkKeyedPos_leaf72c {
    u64 key;
    f32 x;
    f32 y;

    bool operator==(const UnkKeyedPos_leaf72c& o) const {
        return key == o.key && x - g_unk_7101647774 <= o.x && g_unk_7101647774 + x >= o.x &&
               y - g_unk_7101647774 <= o.y && g_unk_7101647774 + y >= o.y;
    }
};

bool fn_7100eaf72c(const base::global::CRntVector<UnkKeyedPos_leaf72c>* a,
                   const base::global::CRntVector<UnkKeyedPos_leaf72c>* b) {
    return *a == *b;
}
