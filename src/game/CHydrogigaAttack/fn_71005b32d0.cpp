// CHydrogigaAttack (reflection: size 0x60): its copy constructor (fn_71005b32d0) and move
// constructor (fn_71005b3414), both the implicit copy.
// Inferred names, layouts and comments are unchecked unless marked.
#include "game/CAttack.h"
#include "base/UnkCloneRecords.h"
#include "game/CHydrogigaAttackLayout.h"

#include <new>

void fn_71005b32d0(CHydrogigaAttack* self, const CHydrogigaAttack* other) {
    new (self) CHydrogigaAttack(*other);
}

void fn_71005b3414(CHydrogigaAttack* self, const CHydrogigaAttack* other) {
    new (self) CHydrogigaAttack(*other);
}
