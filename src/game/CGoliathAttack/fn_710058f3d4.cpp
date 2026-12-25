// CGoliathAttack (reflection: size 0x70): its copy constructor (fn_710058f3d4) and move
// constructor (fn_710058f4cc), both the implicit copy.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CAttack.h"
#include "base/global/CStrId.h"
#include "game/CGoliathAttack.h"

#include <new>

void CGoliathAttack::refl_CopyConstruct(CGoliathAttack* self, const CGoliathAttack* other) {
    new (self) CGoliathAttack(*other);
}

void CGoliathAttack::refl_MoveConstruct(CGoliathAttack* self, const CGoliathAttack* other) {
    new (self) CGoliathAttack(*other);
}
