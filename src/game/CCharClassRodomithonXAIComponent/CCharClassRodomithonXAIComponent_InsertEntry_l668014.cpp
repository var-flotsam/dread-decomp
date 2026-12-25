// CCharClassRodomithonXAIComponent unit (tools/tu_map.py, unit 987): puts a copied or a moved 16-byte entry
// into an array at an index, shifting the later entries up.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/global/CRntVectorInsertValue.h"
#include "types.h"

using base::global::CRntVector;

struct UnkEntry_l668014 {
    u64 field_0x0;
    u64 field_0x8;
};

void fn_7100668014(CRntVector<UnkEntry_l668014>* self, const UnkEntry_l668014& value, u32 index) {
    base::global::InsertValue(self, value, index);
}

void fn_71006681d4(CRntVector<UnkEntry_l668014>* self, UnkEntry_l668014&& value, u32 index) {
    base::global::InsertValue(self, static_cast<UnkEntry_l668014&&>(value), index);
}
