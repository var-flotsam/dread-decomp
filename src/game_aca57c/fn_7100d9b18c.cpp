// Two copies of a record's move constructor: two words, a string id that is copied, a string id
// that is taken over (the source is left holding the empty id), seventeen words and three flags;
// a fourth flag is cleared.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "game/UnkIdRecord60.h"

void fn_7100d9b18c(UnkIdRecord60* self, UnkIdRecord60* other) {
    new (self) UnkIdRecord60(static_cast<UnkIdRecord60&&>(*other));
}
void fn_7100d9be3c(UnkIdRecord60* self, UnkIdRecord60* other) {
    new (self) UnkIdRecord60(static_cast<UnkIdRecord60&&>(*other));
}
