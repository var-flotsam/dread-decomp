// Begin of an array of owned-object lists (base::refl_Begin): the iterator at index 0.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkCollectionIter.h"
#include "game_s2/UnkOwnedList.h"

using UnkListIter = base::UnkCollectionIter<UnkOwnedList>;

void fn_71004bf9a8(const base::global::CRntVector<UnkOwnedList>* v, UnkListIter* out) { *out = UnkListIter(0, v->data); }
