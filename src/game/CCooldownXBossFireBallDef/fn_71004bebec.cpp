// Destroys the lists in an array of owned-object lists and empties it, keeping the storage (CRntVector::Clear;
// fn_71004a8bd4 and its copies are the same).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game_s2/UnkOwnedList.h"

void fn_71004bebec(base::global::CRntVector<UnkOwnedList>* self) { self->Clear(); }
