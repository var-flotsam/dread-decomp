// CTentacle (reflection: size 0x40): its copy constructor (fn_710070baec) and move
// constructor (fn_710070bc3c), both the implicit copy.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/StrIdVectorReserve.h"
#include "reflected/CTentacle.h"

#include <new>

void fn_710070baec(CTentacle* self, const CTentacle* other) {
    new (self) CTentacle(*other);
}

void fn_710070bc3c(CTentacle* self, const CTentacle* other) {
    new (self) CTentacle(*other);
}
