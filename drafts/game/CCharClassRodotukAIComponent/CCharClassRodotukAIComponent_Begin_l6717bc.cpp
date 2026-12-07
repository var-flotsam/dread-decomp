// CCharClassRodotukAIComponent unit: the reflected Begin of an array of 0x30-byte records.
// Names and layouts are placeholders.
#include "base/UnkCollectionIter.h"
#include "base/global/CRntVector.h"
#include "types.h"

struct UnkRecord_71006717bc {
    u64 field_0x0[6];
};

void fn_71006717bc(const base::global::CRntVector<UnkRecord_71006717bc>* v,
                   base::UnkCollectionIter<UnkRecord_71006717bc>* out) {
    base::UnkCollectionIter<UnkRecord_71006717bc> it(0, v->data);
    *out = it;
}
