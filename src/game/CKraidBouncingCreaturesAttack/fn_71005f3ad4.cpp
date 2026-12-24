// CKraidBouncingCreaturesAttack: its copy constructor (fn_71005f3ad4) and move constructor
// (fn_71005f3ba8), both the implicit copy. Inferred names, layouts and comments are unchecked unless marked.
#include "game/AnimationListenerCopy.h"
#include "reflected/CKraidBouncingCreaturesAttack.h"

#include <new>

void fn_71005f3ad4(CKraidBouncingCreaturesAttack* self, const CKraidBouncingCreaturesAttack* other) {
    new (self) CKraidBouncingCreaturesAttack(*other);
}

void fn_71005f3ba8(CKraidBouncingCreaturesAttack* self, const CKraidBouncingCreaturesAttack* other) {
    new (self) CKraidBouncingCreaturesAttack(*other);
}
