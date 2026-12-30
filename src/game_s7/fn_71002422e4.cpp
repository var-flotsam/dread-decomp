// Copies of fn_7100d40cc8, fn_7100d40ba0 (src/game/logic/collision/CCollider/fn_7100d40ba0.cpp), which the binary
// repeats at other addresses: fn_71002422e4, fn_71002421bc.
// The reflected collection functions Begin and End of arrays of reference-counted pointers
// (base::refl_Begin/refl_End; the iterator's cached value releases an owned pointer).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkCollectionIter.h"
#include "game_s2/UnkRefPtr.h"
#include "types.h"

using UnkRefPtrIter = base::UnkCollectionIter<UnkRefPtr>;

void fn_71002421bc(const base::global::CRntVector<UnkRefPtr>* v, UnkRefPtrIter* out) { *out = UnkRefPtrIter(0, v->data); }

void fn_71002422e4(const base::global::CRntVector<UnkRefPtr>* v, UnkRefPtrIter* out) { *out = UnkRefPtrIter(v->count, v->data + v->count); }
