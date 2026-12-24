// CGooplotJumpAttack (reflection: size 0x88): its copy constructor (fn_7100596080) and move
// constructor (fn_710059618c), both the implicit copy.
// Inferred names, layouts and comments are unchecked unless marked.
#include "game/CAttack.h"
#include "game/CGooplotJumpAttackLayout.h"

#include <new>

void fn_7100596080(CGooplotJumpAttack* self, const CGooplotJumpAttack* other) {
    new (self) CGooplotJumpAttack(*other);
}

void fn_710059618c(CGooplotJumpAttack* self, const CGooplotJumpAttack* other) {
    new (self) CGooplotJumpAttack(*other);
}
