// Calls virtual slot 0x110 on each child object of the array at +0x40.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CAbilityLayout.h"
#include "types.h"

void fn_71002fe508(CAbilityComponent* self) {
    CAbility** end = self->end();
    for (CAbility** p = self->begin(); p != end; ++p)
        (*p)->Virtual(0x110);
}
