// CShootDCBones (reflection: size 0x38): its copy constructor (fn_71006197f8) and move
// constructor (fn_7100619938), both the implicit copy.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/StrIdVectorReserve.h"
#include "reflected/CShootDCBones.h"

#include <new>

void fn_71006197f8(CShootDCBones* self, const CShootDCBones* other) {
    new (self) CShootDCBones(*other);
}

void fn_7100619938(CShootDCBones* self, const CShootDCBones* other) {
    new (self) CShootDCBones(*other);
}
