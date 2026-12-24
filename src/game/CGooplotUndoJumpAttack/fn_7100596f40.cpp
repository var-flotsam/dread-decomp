// CGooplotUndoJumpAttack (reflection: size 0x88, parent CGooplotJumpAttack, no fields of its
// own): its copy constructor (fn_7100596f40) and move constructor (fn_710059705c), both the
// implicit copy. Inferred names, layouts and comments are unchecked unless marked.
#include "game/CAttack.h"
#include "game/CGooplotJumpAttackLayout.h"

#include <new>

struct CGooplotUndoJumpAttack : CGooplotJumpAttack {
    ~CGooplotUndoJumpAttack() override;
};

void fn_7100596f40(CGooplotUndoJumpAttack* self, const CGooplotUndoJumpAttack* other) {
    new (self) CGooplotUndoJumpAttack(*other);
}

void fn_710059705c(CGooplotUndoJumpAttack* self, const CGooplotUndoJumpAttack* other) {
    new (self) CGooplotUndoJumpAttack(*other);
}
