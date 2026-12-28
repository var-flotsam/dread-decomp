// CCharClassRodotukAIComponent's unit (tools/tu_map.py): more helpers of its reflected array of
// 0x30-byte trivially copyable entries (base/global/CRntVector.h, base/UnkCollectionIter.h): the iterator
// value's move assignment and grow-to-index.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkCollectionIter.h"
#include "base/global/CRntVector.h"
#include "types.h"

struct UnkRodotukEntry_ovb0072 {
    u32 words[12];
};
static_assert(sizeof(UnkRodotukEntry_ovb0072) == 0x30, "UnkRodotukEntry_ovb0072 layout");

using UnkRodotukIterValue_ovb0072 = base::UnkIterValue<UnkRodotukEntry_ovb0072, u32>;
using UnkRodotukVector_ovb0072 = base::global::CRntVector<UnkRodotukEntry_ovb0072>;

void* fn_7100670b98(void* dst, const void* src) {
    UnkRodotukIterValue_ovb0072* d = static_cast<UnkRodotukIterValue_ovb0072*>(dst);
    return &(*d = static_cast<UnkRodotukIterValue_ovb0072&&>(
                 *static_cast<UnkRodotukIterValue_ovb0072*>(const_cast<void*>(src))));
}

// GrowAt inlined whole (flatten): the original's out-of-line GrowAt copy for this array.
__attribute__((flatten)) UnkRodotukEntry_ovb0072* fn_7100671638(UnkRodotukVector_ovb0072* self, u32 index) { return &self->GrowAt(index); }
