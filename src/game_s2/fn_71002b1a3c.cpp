// The list at the given index of an array of owned-object lists, growing the array first when
// the index is past its end (CRntVector::GrowAt; fn_71004a972c and its copies are the same). The new
// lists are empty ones.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game_s2/UnkOwnedList.h"

// GrowAt inlined whole (flatten): the original's out-of-line GrowAt copy for this array.
__attribute__((flatten)) UnkOwnedList* GrowOwnedListArrayAndGetListAt(base::global::CRntVector<UnkOwnedList>* self, u32 index) { return &self->GrowAt(index); }
