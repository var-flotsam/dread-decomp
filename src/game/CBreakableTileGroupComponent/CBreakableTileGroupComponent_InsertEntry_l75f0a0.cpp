// CBreakableTileGroupComponent's unit (tools/tu_map.py): puts a moved or a copied 16-byte entry into an array
// at an index, shifting the later entries up.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/global/CRntVectorInsertValue.h"
#include "types.h"

using base::global::CRntVector;

struct UnkEntry_l75f0a0 {
    u64 field_0x0;
    u64 field_0x8;
};

void fn_710075f0a0(CRntVector<UnkEntry_l75f0a0>* self, UnkEntry_l75f0a0&& value, u32 index) {
    base::global::InsertValue(self, static_cast<UnkEntry_l75f0a0&&>(value), index);
}

void fn_710075f260(CRntVector<UnkEntry_l75f0a0>* self, const UnkEntry_l75f0a0& value, u32 index) {
    base::global::InsertValue(self, value, index);
}
